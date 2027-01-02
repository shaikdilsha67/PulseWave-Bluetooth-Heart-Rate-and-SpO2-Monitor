/* ===== pulsewave_app.c : application: start-up, measuring loop, display, alerts, Bluetooth, menu ===== */
#include "pulsewave_app.h"                  // use: main application
#include "config.h"                         // use: all project settings and constants
#include "timer.h"                          // use: 1 ms time base
#include "delay.h"                          // use: delay_ms() busy-wait delay
#include "i2c.h"                            // use: I2C driver (start, stop, read, write)
#include "oled.h"                           // use: SSD1306 OLED driver
#include "max30102.h"                       // use: pulse oximeter sensor driver
#include "at25lc512.h"                      // use: EEPROM access (wear-safe write)
#include "setpoints.h"                      // use: alert limits stored in EEPROM
#include "keypad.h"                         // use: keypad reading
#include "rtc.h"                        // use: on-chip RTC driver
#include "hc05.h"                           // use: Bluetooth module output
#include "eint0.h"                          // use: menu button interrupt
#include "buzzer_led.h"                     // use: buzzer and LED alert
#include "hr_spo2.h"                   // use: heart rate and SpO2 algorithm
#include "status.h"                         // use: LOW / NORMAL / HIGH classification and alert logic
#include "bt_format.h"                      // use: Bluetooth text line builder
#include "rtc_set.h"                        // use: RTC field setting and formatting
#include "config_menu.h"                    // use: keypad configuration menu
#include "text_util.h"                      // use: small text-building helpers
#include "ui.h"                             // use: text rows and heart symbol on the OLED
#include "open_screen.h"                    // use: animated start-up screen
#include "heart_anim.h"                     // use: lub-dub heart animation

static u8  sensorOk = 0;                // 1 once the MAX30102 answered
static u32 lastReportMs = 0;            // time of last display/Bluetooth update
static u32 lastPollMs = 0;              // time of last FIFO poll
static u8  spFromEeprom = 0;            // 1 = set points restored from EEPROM at boot

void App_InitHardware(void)                 // initialise every peripheral
{
    Timer_Init();                       // 1 ms time base (needed by EINT0 ISR and keypad)
    BuzzerLed_Init();                   // alert pins
    init_i2c();                         // shared bus: MAX30102 + OLED
    OLED_Init();                        // SSD1306
    UI_ClearAll();                      // blank screen
    HeartAnim_Init();                   // heart animation starts switched off
    At25_Init();                        // SPI0 + EEPROM
    spFromEeprom = Setpoints_Load();    // set points from EEPROM (defaults if blank/corrupt)
    Keypad_Init();                      // 4x4 keypad
    Init_RTC();                         // on-chip RTC (see note: must not reset a running RTC)
    Hc05_Init();                        // UART0 -> HC-05
    Eint0_Init();                       // menu request button
    sensorOk = Max30102_Init();         // pulse oximeter sensor
    Algo_Reset();                       // clean algorithm state
}

static void App_Splash(void)                // show the start-up screen, then the finger prompt
{
#if PW_OPEN_SCREEN                          // play the animation only if enabled in config.h
    OpenScreenInfo info; const Setpoints *sp = Setpoints_Get(); // data shown on the check list
    info.sensorOk = sensorOk; info.spFromEeprom = spFromEeprom;  // pass the sensor and EEPROM status
    info.hrLow = sp->hrLow; info.hrHigh = sp->hrHigh; info.spo2Low = sp->spo2Low;  // pass the active limits
    OpenScreen_Play(&info);             // animated start-up screen (open_screen.c)
#endif                                      // end of the conditional block
    UI_ClearAll();                      // then straight on to measurement
    UI_Line(0, "PULSEWAVE");            // permanent header
    UI_Line(3, "PLACE FINGER");         // TC01: prompt after the splash
}

static void App_PollSensor(void)            // read all waiting sensor samples
{
    u32 red, ir; u8 n, k;               // sample values, FIFO count, loop guard
    if ((Timer_Millis() - lastPollMs) < PW_SENSOR_POLL_MS) { return; } // not time yet
    lastPollMs = Timer_Millis();            // remember when we polled
    n = Max30102_SamplesAvailable();    // how many samples are waiting
    for (k = 0; k < n; k++)             // drain them all
    {
        Max30102_ReadSample(&red, &ir); // one RED + IR pair
        Algo_ProcessSample(red, ir);    // filter, detect beats, accumulate SpO2
    }
}

static void App_Report(void)                // once per second: validate, classify, alert, display, send
{
    AlgoResult r; Status_t hs, ss;      // algorithm result and the two statuses
    char line[24]; char bt[64]; char *p;// OLED text, Bluetooth text, write pointer
    u8 abnormal, alertOn;                   // 1 = reading outside limits, 1 = alert active
   // u8 heart = HEART_NONE;              // symbol for this report

    if (!sensorOk) { sensorOk = Max30102_Init(); } // retry if the sensor was missing
    Algo_GetResult(&r);                 // newest values

    if (!sensorOk)                      // sensor still missing
    {
        UI_TextRow(2, "SENSOR ERROR"); UI_TextRow(3, "CHECK MAX30102"); UI_TextRow(4, ""); UI_TextRow(5, "");  // tell the user the sensor is missing
         HeartAnim_Set(HA_OFF, 0);       // no heart
    }
    else if (!r.finger)                 // TC03: no finger
    {
        UI_Line(1, ""); UI_TextRow(2, "NO FINGER"); UI_TextRow(3, "PLACE FINGER ON"); UI_TextRow(4, "THE SENSOR"); UI_TextRow(5, "");  // ask the user to place a finger
        Status_AlertReset(); BuzzerLed_Set(0);      // no alert without a reading
        Bt_FormatNoFinger(bt); Hc05_SendLine(bt);   // "No finger" line to the phone
       // heart = HEART_NONE;                         // no heart without a finger
       HeartAnim_Set(HA_OFF, 0);                   // no heart without a finger
    }
    else if (!r.valid)                  // TC05: settling or motion, nothing classified or sent
    {
        UI_TextRow(2, r.motion ? "HOLD STILL" : "MEASURING..."); UI_TextRow(3, ""); UI_TextRow(4, ""); UI_TextRow(5, "");  // tell the user to hold still or wait
       // heart = HEART_OUTLINE;                      // measuring: empty heart
         HeartAnim_Set(HA_MEASURING, 0);             // measuring: heart beats at the default rate

    }
    else                                // good reading
    {
        const Setpoints *sp = Setpoints_Get(); // active set points
        hs = Status_ClassifyHr(r.bpm, sp);     // TC06, TC07
        ss = Status_ClassifySpo2(r.spo2, sp);  // TC08
        abnormal = (u8)(hs != ST_NORMAL || ss != ST_NORMAL);  // abnormal if either value is LOW or HIGH
        alertOn = Status_AlertUpdate(abnormal);// TC10..TC12
        BuzzerLed_Set(alertOn);                // buzzer + LED
        UI_Line(1, alertOn ? "ALERT!" : "");   // visible alert marker
        p = Txt_Str(line, "HR:   "); p = Txt_U32(p, r.bpm); Txt_Str(p, " BPM"); UI_TextRow(2, line);  // row 2: heart rate
        p = Txt_Str(line, "STATUS: "); Txt_Str(p, Status_Text(hs));            UI_TextRow(3, line);  // row 3: heart-rate status
        p = Txt_Str(line, "SPO2: ");   p = Txt_U32(p, r.spo2); Txt_Str(p, " %"); UI_TextRow(4, line);  // row 4: SpO2
        p = Txt_Str(line, "STATUS: "); Txt_Str(p, Status_Text(ss));            UI_TextRow(5, line);  // row 5: SpO2 status
       /* Bt_FormatReading(bt, r.bpm, hs, r.spo2, ss); // one text line per valid reading
        Hc05_SendLine(bt);                           // TC41, TC43
        beatToggle ^= 1;                             // alternate every second
        heart = beatToggle ? HEART_FILLED : HEART_OUTLINE; // beating heart
        */
        Bt_FormatReading(bt, r.bpm, hs, r.spo2, ss); // one text line per valid reading
        Hc05_SendLine(bt);                           // TC41, TC43
        HeartAnim_Set(HA_BEATING, r.bpm);            // heart follows the measured BPM

        }
    RtcSet_FormatDate(line); UI_Line(6, line);       // date + day name
    RtcSet_FormatTime(line); UI_Line(7, line);       // time
   // UI_Heart(heart);                                 // big heart beside the readings: solid/outline = beating, blank = no finger
}

static void App_OpenMenu(void)              // run the keypad menu, then resume measuring
{
    BuzzerLed_Set(0);                   // silence the alert while configuring
    ConfigMenu_Run();                   // measurement is paused here (TC16, TC19..TC36)
    Eint0_ClearRequest();               // forget presses that happened inside the menu
    Status_AlertReset();                // start alert counting afresh
    Algo_Reset();                       // old samples are stale
    if (sensorOk) { Max30102_FlushFifo(); } // drop everything the sensor buffered meanwhile
    UI_Line(0, "PULSEWAVE");            // redraw header
   // UI_Heart(HEART_NONE);               // heart returns with the next report
    HeartAnim_Set(HA_OFF, 0);           // heart returns with the next report
   lastReportMs = Timer_Millis();      // next report in one second
}

void App_Run(void)                          // main program loop (never returns)
{
    App_InitHardware();                 // everything on
    App_Splash();                       // splash then "place finger"
    lastReportMs = Timer_Millis();      // start the 1 s cycle
    for (;;)                                // run forever
    {
        if (Eint0_TakeRequest()) { App_OpenMenu(); } // EINT0 flag -> menu (TC16, TC25)
        if (sensorOk) { App_PollSensor(); }          // keep the FIFO drained
        HeartAnim_Tick();                            // advance the lub-dub animation on every pass (non-blocking)
        if ((Timer_Millis() - lastReportMs) >= PW_REPORT_PERIOD_MS) // once per second
        {
            lastReportMs += PW_REPORT_PERIOD_MS;     // fixed cadence, no drift
            App_Report();                            // display + alert + Bluetooth
        }
    }
}
