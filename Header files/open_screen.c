/* ===== open_screen.c : animated start-up screen (ECG sweep, typed title, system check) ===== */
/* This file is self-contained: it has its OWN heart picture and does not share anything with the measuring screen. */
#include "open_screen.h"                    // use: animated start-up screen
#include "ui.h"                             // use: UI_Line, UI_ClearAll, UI_DrawBytes
#include "oled.h"                           // use: OLED_SetCursor, OLED_WriteString (own title rows)
#include "delay.h"                          // use: delay_ms() busy-wait delay
#include "text_util.h"                      // use: small text-building helpers

#define ECG_PAGE      3                     // ECG trace occupies pages 3,4,5 (24 pixel rows)
#define ECG_STEP      4                     // columns drawn per animation frame
#define ECG_FRAME_MS  25                    // delay between frames
#define TYPE_MS       90                    // delay between typed title letters
#define TITLE_INDENT  "      "              // 6 spaces: centres the 9-letter title
#define HEART_COL     108                   // start-up heart: top-right, pages 0 and 1, 16 px wide
#define ROW_COLS      17                    // title rows are 17 characters (102 px) so they stop before the heart
#define HRT_NONE      0                     // heart state: erased
#define HRT_RELAX     1                     // heart state: small (relaxed)
#define HRT_BEAT      2                     // heart state: big (contracted)

/* one heartbeat (P wave, QRS spike, T wave) as 32 y-positions, 0 = top row of the trace area, 12 = baseline */
static const u8 ecgY[32] =                  // one ECG heartbeat as 32 heights
{
    12,12,12,12,12,12,11,10,11,12,12,14,3,0,20,15,  // flat line, small P bump, sharp QRS spike
    12,12,12,12,11,9,8,9,11,12,12,12,12,12,12,12    // T wave bump, then flat line
};

static const u8 heartBig[2][16] =       // contracted heart, 16x16: [0] = page 0 bytes, [1] = page 1 bytes (bit0 = top pixel)
{
    {0x7C,0xFE,0xFF,0xFF,0xFF,0xFF,0xFE,0xFC,0xFC,0xFE,0xFF,0xFF,0xFF,0xFF,0xFE,0x7C},
    {0x00,0x00,0x01,0x03,0x07,0x0F,0x1F,0x3F,0x3F,0x1F,0x0F,0x07,0x03,0x01,0x00,0x00}
};
static const u8 heartSmall[2][16] =     // relaxed heart, 12x12 centred in the same 16x16 box (makes the throb)
{
    {0x00,0x00,0x70,0xF8,0xFC,0xFC,0xF8,0xF0,0xF0,0xF8,0xFC,0xFC,0xF8,0x70,0x00,0x00},
    {0x00,0x00,0x00,0x00,0x01,0x03,0x07,0x0F,0x0F,0x07,0x03,0x01,0x00,0x00,0x00,0x00}
};

static void Heart(u8 state)                 // draw the start-up heart in one of its three states
{
    static const u8 blank[16] = {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0}; // erase pattern
    const u8 *top, *bottom;                 // bytes for page 0 and page 1
    if (state == HRT_BEAT)       { top = heartBig[0];   bottom = heartBig[1]; }   // contracted (big)
    else if (state == HRT_RELAX) { top = heartSmall[0]; bottom = heartSmall[1]; } // relaxed (small)
    else                         { top = blank;         bottom = blank; }         // nothing
    UI_DrawBytes(0, HEART_COL, top, 16);    // upper 8 pixel rows
    UI_DrawBytes(1, HEART_COL, bottom, 16); // lower 8 pixel rows
}

static void Row(u8 page, const char *text)  // title row that stops before the heart
{
    char b[ROW_COLS + 1]; u8 i = 0;         // padded copy of the text
    while (i < ROW_COLS && text[i]) { b[i] = text[i]; i++; } // copy up to 17 characters
    while (i < ROW_COLS) { b[i++] = ' '; }  // pad with spaces to erase old text
    b[ROW_COLS] = 0;                        // end of text
    OLED_SetCursor(page, 0);                // start of the row
    OLED_WriteString(b);                    // draw it
}

static void Pulse(u8 times)                 // the heart throbs a few times
{
    u8 i;                                   // loop counter
    for (i = 0; i < times; i++)             // repeat the beat the requested number of times
    {
        Heart(HRT_BEAT);  delay_ms(110);    // contract (big)
        Heart(HRT_RELAX); delay_ms(110);    // relax (small)
    }
}

static void Ecg_Column(u8 x, u8 *c)         // pixel bytes of trace column x (c[0..2] = pages 3..5)
{
    u8 y1 = ecgY[x & 31];                   // height at this column
    u8 y0 = x ? ecgY[(x - 1) & 31] : y1;    // height at the previous column
    u8 lo = (y0 < y1) ? y0 : y1;            // line from previous point ...
    u8 hi = (y0 < y1) ? y1 : y0;            // ... to this point, so steep spikes stay connected
    u8 r;                                   // pixel row
    c[0] = 0; c[1] = 0; c[2] = 0;           // start with an empty column
    for (r = lo; r <= hi; r++) { c[r >> 3] |= (u8)(1 << (r & 7)); } // set the pixels of the segment
}

static void Phase_Ecg(void)                 // phase 1: ECG line sweeps across, heart beats on each QRS spike
{
    u8 x, k, p;                             // column, step index, page
    u8 c[3];                                // one column
    u8 buf[3][ECG_STEP];                    // ECG_STEP columns for each of the three pages
    for (x = 0; x < 128; x += ECG_STEP)     // sweep from the left edge to the right edge
    {
        for (k = 0; k < ECG_STEP; k++)      // build the next few columns in RAM
        {
            Ecg_Column((u8)(x + k), c);     // compute the pixels of one trace column
            buf[0][k] = c[0]; buf[1][k] = c[1]; buf[2][k] = c[2]; // store the column for pages 3, 4 and 5
        }
        for (p = 0; p < 3; p++) { UI_DrawBytes((u8)(ECG_PAGE + p), x, buf[p], ECG_STEP); } // send them
        if ((x & 31) >= 8 && (x & 31) <= 12) { Heart(HRT_BEAT); }  // spike passing: heart contracts
        else                                 { Heart(HRT_RELAX); } // otherwise relaxed
        delay_ms(ECG_FRAME_MS);             // frame time
    }
}

static void Phase_Title(void)               // phase 2: title is typed letter by letter, subtitle appears
{
    const char *name = "PULSEWAVE";         // title text
    char t[22]; char *p; u8 n, i;           // line buffer, write pointer, counters
    for (n = 1; n <= 9; n++)                // show one more letter each time
    {
        p = Txt_Str(t, TITLE_INDENT);       // centre the title
        for (i = 0; i < n; i++) { *p++ = name[i]; } // first n letters
        *p = 0;                             // end the text
        Row(0, t);                          // draw the title row
        delay_ms(TYPE_MS);                  // pause between letters
    }
    Row(1, "HR + SPO2 MONITOR");            // subtitle
    Pulse(2);                               // heart beats twice
}


/*
static void Phase_Checks(const OpenScreenInfo *info)  // phase 3: system check list appears line by line
{
    char l[24]; char *p; u8 r;              // line buffer, pointer, row
    for (r = 2; r < 8; r++) { UI_Line(r, ""); } // clear the ECG area and below (title stays)
    UI_Line(3, info->sensorOk ? "SENSOR      OK" : "SENSOR      FAIL");  // sensor check result
    Pulse(1);                               // one heartbeat
    UI_Line(4, info->spFromEeprom ? "SET POINTS  EEPROM" : "SET POINTS  DEFAULT"); // where the set points came from
    Pulse(1);                               // one heartbeat
    p = Txt_Str(l, "HR ");  p = Txt_U32(p, info->hrLow);  p = Txt_Str(p, "-"); p = Txt_U32(p, info->hrHigh); // build "HR low-high"
    p = Txt_Str(p, " SPO2 "); Txt_U32(p, info->spo2Low); // add the SpO2 limit
    UI_Line(5, l);                          // active limits
    Pulse(2);                               // two heartbeats
    UI_Line(7, "  READY");                  // done
    delay_ms(600);                          // hold the final screen
}
*/

void OpenScreen_Play(const OpenScreenInfo *info)  // play the whole start-up animation
{
    UI_ClearAll();                          // clean screen
    Heart(HRT_RELAX);                       // heart appears first
    delay_ms(300);                          // short pause
    Phase_Ecg();                            // 1: ECG sweep
    Phase_Title();                          // 2: title
    delay_s(2);                          // short pause
    //Phase_Checks(info);                     // 3: check list
    UI_ClearAll();                          // leave a clean screen for the measuring screen
}
