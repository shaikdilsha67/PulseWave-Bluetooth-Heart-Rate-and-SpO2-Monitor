  /* ===== config.h : ALL settings in one place: pins, limits, timings, algorithm tuning ===== */
#ifndef PW_CONFIG_H                         // header guard: stops this file being included twice
#define PW_CONFIG_H                         // header guard name
#include "types.h"                      // project types: u8,u16,u32,s8,s32,f32

/* ---------- build selector: 0 = normal firmware, 1..4 = bench self-tests ---------- */
#define PW_OPEN_SCREEN       1          // 1 = play the opening animation at power-up, 0 = skip it
#define PW_SELFTEST          0          // 1=I2C ID (TC02) 2=keypad (TC18) 3=classify+format (TC06-09,41) 4=EEPROM (TC13,15)

/* ---------- clocks (PLL must already give CCLK = 60 MHz, VPBDIV = /4) ---------- */
#define PW_FOSC_HZ           12000000UL // crystal frequency
#define PW_PCLK_HZ           ((PW_FOSC_HZ*5UL)/4UL) // peripheral clock = 15 MHz

/* ---------- pins (all on port 0) ---------- */
#define PW_BUZZER_PIN        8          // P0.8 -> buzzer driver (active high)
#define PW_LED_PIN           9          // P0.9 -> alert LED (active high)
/* EINT0 = P0.16, I2C = P0.2/P0.3, SPI0 = P0.4-P0.7, UART0 = P0.0/P0.1, keypad = P1.16-P1.23 */

/* ---------- I2C device address (7-bit) ---------- */
#define PW_MAX30102_ADDR     0x57       // MAX30102 7-bit address

/* ---------- EEPROM layout (AT25LC512) ---------- */
#define PW_EE_ADDR_MARKER    0x0000     // validity marker
#define PW_EE_ADDR_HR_LOW    0x0001     // heart-rate low set point
#define PW_EE_ADDR_HR_HIGH   0x0002     // heart-rate high set point
#define PW_EE_ADDR_SPO2_LOW  0x0003     // SpO2 low set point
#define PW_EE_ADDR_CHECKSUM  0x0004     // checksum of the four bytes above
#define PW_EE_MARKER         0xA5       // marker value that means "data valid"

/* ---------- factory defaults ---------- */
#define PW_DEF_HR_LOW        60         // BPM below this  -> LOW
#define PW_DEF_HR_HIGH       100        // BPM above this  -> HIGH   (60..100 inclusive = NORMAL, TC09)
#define PW_DEF_SPO2_LOW      94         // SpO2 below this -> LOW    (94 and above = NORMAL, TC09)

/* ---------- allowed set point ranges (keypad validation) ---------- */
#define PW_HR_SET_MIN        30             // lowest heart-rate set point allowed
#define PW_HR_SET_MAX        220            // highest heart-rate set point allowed
#define PW_SPO2_SET_MIN      50             // lowest SpO2 set point allowed
#define PW_SPO2_SET_MAX      99             // highest SpO2 set point allowed

/* ---------- alert / timing ---------- */
#define PW_ALERT_COUNT       3          // consecutive abnormal valid readings before buzzer
#define PW_REPORT_PERIOD_MS  1000       // display + Bluetooth period
#define PW_SENSOR_POLL_MS    10         // FIFO poll period
#define PW_EINT_LOCKOUT_MS   250        // ignore EINT0 bounces for this long (TC17)
#define PW_KEY_DEBOUNCE_MS   20         // keypad debounce time
#define PW_KEYMAP            "123A456B789C*0#D"  // key 1..16 -> character (row major)

/* ---------- sensor setup ---------- */
#define PW_SAMPLE_RATE_HZ    50         // effective rate = 200 sps / average 4
#define PW_LED_CURRENT       0x24       // LED pulse amplitude (about 7 mA)
#define PW_FINGER_IR_MIN     50000UL    // IR below this = no finger (tune for your module)

/* ---------- algorithm tuning ---------- */
#define ALGO_DC_ALPHA        0.015625f  // DC tracker coefficient in normal running (1/64)
#define ALGO_DC_ALPHA_FAST   0.125f     // DC tracker coefficient right after finger placement (1/8)
#define ALGO_FAST_SAMPLES    50         // use the fast DC tracker for the first 1 s
#define ALGO_MIN_AC          80.0f      // smallest AC amplitude accepted as a pulse
#define ALGO_AMP_DECAY       0.99f      // decay of the running peak amplitude
#define ALGO_MIN_GAP         15         // min samples between beats (300 ms)
#define ALGO_IV_MIN          15         // shortest valid beat interval, samples (200 BPM)
#define ALGO_IV_MAX          100        // longest valid beat interval, samples (30 BPM)
#define ALGO_SETTLE_SAMPLES  100        // 2 s after finger placed before a reading is valid
#define ALGO_MOTION_FRAC     0.08f      // |AC| above 8 % of DC = motion
#define ALGO_HOLDOFF         50         // samples to wait after motion (1 s)
#define ALGO_WIN             100        // SpO2 window length, samples (2 s)
#define ALGO_HR_VALID_MIN    30         // realistic BPM range
#define ALGO_HR_VALID_MAX    220        // highest realistic BPM (upper end of valid range)
#define ALGO_SPO2_VALID_MIN  70         // realistic SpO2 range
#define ALGO_SPO2_A          (-45.060f) // SpO2 = A*R*R + B*R + C  (needs calibration, see TC49)
#define ALGO_SPO2_B          30.354f    // SpO2 curve coefficient B
#define ALGO_SPO2_C          94.845f    // SpO2 curve coefficient C
#endif                                      // end of header guard

