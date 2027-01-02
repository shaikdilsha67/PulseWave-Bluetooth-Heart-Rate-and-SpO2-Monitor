/* ===== config_menu.c : keypad menu: change set points and the RTC (opened by the EINT0 button) ===== */
#include "config_menu.h"                    // use: keypad configuration menu
#include "config.h"                         // use: all project settings and constants
#include "keypad.h"                         // use: keypad reading
#include "ui.h"                             // use: text rows and heart symbol on the OLED
#include "timer.h"                          // use: 1 ms time base
#include "delay.h"                          // use: delay_ms() busy-wait delay
#include "setpoints.h"                      // use: alert limits stored in EEPROM
#include "rtc_set.h"                        // use: RTC field setting and formatting
#include "text_util.h"                      // use: small text-building helpers

#define SCR_EXIT      0                 // leave the menu
#define SCR_MAIN      1                 // main menu
#define SCR_SETPOINTS 2                 // set points menu
#define SCR_DATETIME  3                 // date and time menu
#define ENTRY_OK      1                 // a value was typed and accepted with #
#define ENTRY_EXIT    0                 // C pressed on the entry screen

static u32 lastClockMs;                 // last time the clock rows were refreshed

static void Menu_DrawClock(void)        // rows 6 and 7 always show the RTC (visible while editing)
{
    char b[24];                         // text buffer
    RtcSet_FormatDate(b); UI_Line(6, b);// "DD/MM/YYYY DAY"
    RtcSet_FormatTime(b); UI_Line(7, b);// "HH:MM:SS"
}

static char Menu_WaitKey(void)          // wait for a key, keep the clock alive meanwhile
{
    char k;                             // pressed key
    for (;;)                                // repeat until a return leaves the loop
    {
        k = Keypad_GetKey();            // debounced, once per press
        if (k) { return k; }            // got one
        if ((Timer_Millis() - lastClockMs) >= 1000) // refresh clock once per second
        {
            lastClockMs = Timer_Millis();   // remember when the clock was last redrawn
            Menu_DrawClock();               // redraw date and time
        }
    }
}

static void Menu_Message(const char *l1, const char *l2) // short feedback screen
{
    UI_Line(2, "");
        UI_Line(3, l1);
        UI_Line(4, l2);
        UI_Line(5, ""); // rows 2..5 hold the message
    delay_ms(1000);                     // leave it readable
}



static u8 Menu_Entry(const char *name, u32 current, u8 maxDigits, u32 *out)  // value entry screen: digits, Backspace (*), Enter (#), Exit (C)
{
    char buf[6]; u8 len = 0;            // typed digits (max 4 + terminator)
    char line[24]; char *p; char k;     // display text, pointer, key
    u32 v; u8 i;                        // converted value, loop counter
    buf[0] = 0;                         // empty entry
    UI_Line(0, name);
        UI_Line(1, "");   // item name
    p = Txt_Str(line, "NOW: "); 
        Txt_U32(p, current);
        UI_Line(2, line); // current value
    UI_Line(3, "0-9 DIGITS  # ENTER");
        UI_Line(4, "* BACK       C EXIT");  // key help on rows 3 and 4
    UI_Line(5, "NEW: <");               // empty buffer with cursor
    for (;;)                                // repeat until a return leaves the loop
    {
        k = Menu_WaitKey();             // next key
        if (k >= '0' && k <= '9')       // digit
        {
            if (len < maxDigits) 
                        {
                        buf[len++] = k; 
                        buf[len] = 0;
                        } // extra digits ignored (TC32)
        }
        else if (k == '*')              // Backspace
        {
            if (len > 0)
                         {
                          len--;
                          buf[len] = 0;
                         } // empty buffer: nothing happens (TC30)
        }
        else if (k == '#')              // Enter
        {
            if (len > 0)                // empty Enter is ignored (TC31)
            {
                v = 0;                      // start the number at zero
                for (i = 0; i < len; i++) 
                                { 
                                v = v * 10 + (u32)(buf[i] - '0');
                                } // text -> number
                *out = v;                   // hand the typed number to the caller
                return ENTRY_OK;            // tell the caller a value was entered
            }
        }
        else if (k == 'C') 
                {
                 return ENTRY_EXIT; 
                } // Exit from any screen (TC20, TC22)
        /* any other key (A, B, D) is ignored here (TC24) */
        p = Txt_Str(line, "NEW: "); 
                p = Txt_Str(p, buf);
                Txt_Str(p, "<"); // show buffer + cursor
        UI_Line(5, line);                   // show the digits typed so far
		}
}



 /*
static u8 Menu_Main(void)                   // main menu screen
{
    UI_Line(0, "MAIN MENU"); ^M
        UI_Line(1, ""); ^M
        UI_Line(2, "A  SET POINTS");  // draw the main menu (rows 0 to 2)
    UI_Line(3, "B  DATE AND TIME");^M
    UI_Line(4, "C  EXIT");^M
        UI_Line(5, "");  // draw the main menu (rows 3 to 5)
    for (;;)                                // repeat until a return leaves the loop
    {
        char k = Menu_WaitKey();        // wait for a choice
        if (k == 'A')^M
                { ^M
                 return SCR_SETPOINTS; // A: go to the set points menu^M
            }
        if (k == 'B')^M
                {^M
                 return SCR_DATETIME; // B: go to the date and time menu^M
                }
        if (k == 'C') ^M
                { ^M
                return SCR_EXIT;                 // C: leave the menu^M
                }
    }
}
*/
static u8 Menu_Main(void)                   // main menu screen^M
{
    for (;;)                                // repeat until a return leaves the loop^M
    {
        char k;                             // pressed key^M
        UI_Line(0, "MAIN MENU"); UI_Line(1, ""); UI_Line(2, "A  SET POINTS");  // draw the main menu (rows 0 to 2)^M
        UI_Line(3, "B  DATE AND TIME"); UI_Line(4, "C  EXIT"); UI_Line(5, "");  // draw the main menu (rows 3 to 5)^M
        k = Menu_WaitKey();                 // wait for a choice^M
        if (k == 'A') { return SCR_SETPOINTS; }  // A: go to the set points menu^M
        if (k == 'B') { return SCR_DATETIME; }   // B: go to the date and time menu^M
        if (k == 'C') { return SCR_EXIT; }       // C: leave the menu^M
        Menu_Message("INVALID INPUT", "ENTER A, B OR C");  // any other key: tell the user and draw the menu again^M
    }
}
/*
static u8 Menu_SetPoints(void)              // set points menu screen
{
    static const char *names[3] = {"HEART RATE LOW", "HEART RATE HIGH", "SPO2 LOW"};  // titles of the three set points
    char k; u8 item; u32 val; SpResult r;   // pressed key, chosen item, typed value, result code
    UI_Line(0, "SET POINTS");^M
        UI_Line(1, "");^M
        UI_Line(2, "1  HEART RATE LOW");  // draw the set points menu (rows 0 to 2)
    UI_Line(3, "2  HEART RATE HIGH");^M
        UI_Line(4, "3  SPO2 LOW"); ^M
        UI_Line(5, "C  EXIT");  // draw the set points menu (rows 3 to 5)
    for (;;)                                // repeat until a return leaves the loop
    {
        k = Menu_WaitKey();                 // wait for a key press
        if (k == 'C') ^M
                { ^M
                return SCR_EXIT;   // C: leave the menu^M
                }
        if (k < '1' || k > '3') ^M
                {^M
                 continue;        // other keys do nothing^M
                }
        item = (u8)(k - '1');           // 0..2
        {
            const Setpoints *sp = Setpoints_Get(); // current values
            u32 cur = (item == 0) ? sp->hrLow : (item == 1) ? sp->hrHigh : sp->spo2Low;  // current value of the chosen set point
            if (Menu_Entry(names[item], cur, 3, &val) == ENTRY_EXIT)^M
                        {^M
                         return SCR_EXIT;        // ask for the new value (C aborts)^M
                        }
        }
        r = Setpoints_Set((SpItem)item, val); // validate, apply, save to EEPROM
        if (r == SP_OK)         ^M
                {^M
                 Menu_Message("SAVED", "");              // saved successfully^M
                }
        else if (r == SP_ERR_ORDER) ^M
                {^M
                 Menu_Message("REJECTED", "LOW MUST BE < HIGH");  // rejected: low must stay below high^M
                }
        else                        ^M
                {^M
                 Menu_Message("REJECTED", "OUT OF RANGE");      // rejected: value outside the allowed range^M
                }
        return SCR_MAIN;                // main menu again after Enter (TC23)
    }
}^M
*/
static u8 Menu_SetPoints(void)              // set points menu screen^M
{
    static const char *names[3] = {"HEART RATE LOW", "HEART RATE HIGH", "SPO2 LOW"};  // titles of the three set points^M
    char k; u8 item; u32 val; SpResult r;   // pressed key, chosen item, typed value, result code^M
    for (;;)                                // repeat until a return leaves the loop^M
    {
        UI_Line(0, "SET POINTS"); UI_Line(1, ""); UI_Line(2, "1  HEART RATE LOW");  // draw the set points menu (rows 0 to 2)^M
        UI_Line(3, "2  HEART RATE HIGH"); UI_Line(4, "3  SPO2 LOW"); UI_Line(5, "C  EXIT");  // draw the set points menu (rows 3 to 5)^M
        k = Menu_WaitKey();                 // wait for a key press^M
        if (k == 'C') { return SCR_EXIT; }  // C: leave the menu^M
        if (k < '1' || k > '3')             // not 1, 2 or 3^M
        {
            Menu_Message("INVALID INPUT", "ENTER 1, 2 OR 3");  // tell the user^M
            continue;                       // draw the menu again and ask again^M
        }
        item = (u8)(k - '1');               // 0..2^M
        {
            const Setpoints *sp = Setpoints_Get(); // current values^M
            u32 cur = (item == 0) ? sp->hrLow : (item == 1) ? sp->hrHigh : sp->spo2Low;  // current value of the chosen set point^M
            if (Menu_Entry(names[item], cur, 3, &val) == ENTRY_EXIT) { return SCR_EXIT; }  // ask for the new value (C aborts)^M
        }
        r = Setpoints_Set((SpItem)item, val); // validate, apply, save to EEPROM^M
        if (r == SP_OK)             { Menu_Message("SAVED", ""); }  // saved successfully^M
        else if (r == SP_ERR_ORDER) { Menu_Message("REJECTED", "LOW MUST BE < HIGH"); }  // rejected: low must stay below high^M
        else                        { Menu_Message("REJECTED", "OUT OF RANGE"); }  // rejected: value outside the allowed range^M
        return SCR_MAIN;                    // main menu again after Enter (TC23)^M
    }
}
/*
static u8 Menu_DateTime(void)               // date and time menu screen
{
    static const char *names[7] = {"HOUR", "MINUTE", "SECOND", "DATE", "MONTH", "YEAR", "DAY OF WEEK 1=MON"};  // titles of the seven RTC fields
    char k; u8 f; u32 val;                  // pressed key, chosen field, typed value
    UI_Line(0, "DATE AND TIME");^M
        UI_Line(1, "1 HOUR   2 MINUTE");  // draw the date and time menu (rows 0 and 1)
    UI_Line(2, "3 SECOND 4 DATE"); ^M
        UI_Line(3, "5 MONTH  6 YEAR");  // draw the date and time menu (rows 2 and 3)
    UI_Line(4, "7 DAY OF WEEK");^M
        UI_Line(5, "C  EXIT");  // draw the date and time menu (rows 4 and 5)
    for (;;)                                // repeat until a return leaves the loop
    {
        k = Menu_WaitKey();                 // wait for a key press
        if (k == 'C')^M
                {^M
                 return SCR_EXIT;                // C: leave the menu^M
                }
        if (k < '1' || k > '7') ^M
                {^M
                 continue;          // other keys do nothing^M
                }
        f = (u8)(k - '1');              // field index = RtcField
        if (Menu_Entry(names[f], RtcSet_GetField((RtcField)f), RtcSet_MaxDigits((RtcField)f), &val) == ENTRY_EXIT)  // ask for the new value (C aborts)
        {
            return SCR_EXIT;            // typed value discarded, old kept (TC22)
        }
        if (RtcSet_Apply((RtcField)f, val)) ^M
                {^M
                 Menu_Message("SAVED", "");        // valid: written to the RTC^M
                }
        else                                ^M
                {^M
                 Menu_Message("REJECTED", "OLD VALUE KEPT"); ^M
                }// invalid: the old value stays
        Menu_DrawClock();               // show the change at once
        return SCR_MAIN;                // back to the main menu after Enter
    }
}^M
*/

static u8 Menu_DateTime(void)               // date and time menu screen^M
{
    static const char *names[7] = {"HOUR", "MINUTE", "SECOND", "DATE", "MONTH", "YEAR", "DAY OF WEEK 1=MON"};  // titles of the seven RTC fields^M
    char k; u8 f; u32 val;                  // pressed key, chosen field, typed value^M
    for (;;)                                // repeat until a return leaves the loop^M
    {
        UI_Line(0, "DATE AND TIME"); UI_Line(1, "1 HOUR   2 MINUTE");  // draw the date and time menu (rows 0 and 1)^M
        UI_Line(2, "3 SECOND 4 DATE"); UI_Line(3, "5 MONTH  6 YEAR");  // draw the date and time menu (rows 2 and 3)^M
        UI_Line(4, "7 DAY OF WEEK"); UI_Line(5, "C  EXIT");  // draw the date and time menu (rows 4 and 5)^M
        k = Menu_WaitKey();                 // wait for a key press^M
        if (k == 'C') { return SCR_EXIT; }  // C: leave the menu^M
        if (k < '1' || k > '7')             // not 1 to 7^M
        {
            Menu_Message("INVALID INPUT", "ENTER 1 TO 7");  // tell the user^M
            continue;                       // draw the menu again and ask again^M
        }
        f = (u8)(k - '1');                  // field index = RtcField^M
        if (Menu_Entry(names[f], RtcSet_GetField((RtcField)f), RtcSet_MaxDigits((RtcField)f), &val) == ENTRY_EXIT)  // ask for the new value (C aborts)^M
        {
            return SCR_EXIT;                // typed value discarded, old kept (TC22)^M
        }
        if (RtcSet_Apply((RtcField)f, val)) { Menu_Message("SAVED", ""); }  // valid: written to the RTC^M
        else                                { Menu_Message("REJECTED", "OLD VALUE KEPT"); }  // invalid: the old value stays^M
        Menu_DrawClock();                   // show the change at once^M
        return SCR_MAIN;                    // back to the main menu after Enter^M
    }
}


void ConfigMenu_Run(void)                   // run the whole keypad menu until the user exits
{
    u8 screen = SCR_MAIN;               // start at the main menu
    UI_ClearAll();                      // clean slate
    lastClockMs = Timer_Millis();       // clock refresh timer
    Menu_DrawClock();                   // show the clock immediately
    while (screen != SCR_EXIT)          // keep showing screens until Exit
    {
        if (screen == SCR_MAIN)           { screen = Menu_Main(); }  // show the main menu
        else if (screen == SCR_SETPOINTS) { screen = Menu_SetPoints(); }  // show the set points menu
        else                              { screen = Menu_DateTime(); }  // show the date and time menu
    }
    UI_ClearAll();                      // measurement screen is redrawn by the app
}
