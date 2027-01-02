/* ===== ui.c : OLED helpers: one text row, raw pixels, heart symbol ===== */
#include "ui.h"                             // use: text rows and heart symbol on the OLED
#include "oled.h"                       // your SSD1306 driver
#include "i2c.h"                        // raw data bytes for the custom symbol

#define BIG_HEART_COL 104               // big heart: 16 px wide, in the free area right of the readings
#define BIG_HEART_PAGE 2                // big heart occupies pages 2 and 3 (rows 16-31)
#define ROW_COLS 15                     // text rows beside the big heart are 15 characters (90 px) wide

void UI_Line(u8 page, const char *text)     // overwrite one text row of the OLED
{
    char b[UI_COLS + 1]; u8 i = 0;      // padded copy of the text
    while (i < UI_COLS && text[i]) { b[i] = text[i]; i++; } // copy up to 21 chars
    while (i < UI_COLS) { b[i++] = ' '; } // pad the rest so old text is erased
    b[UI_COLS] = 0;                     // terminate
    OLED_SetCursor(page, 0);            // start of this row
    OLED_WriteString(b);                // draw it
}

void UI_ClearAll(void)                      // clear the whole OLED
{
    OLED_Clear();                       // all pixels off
}

void UI_DrawBytes(u8 page, u8 col, const u8 *data, u8 n)  // draw raw pixel columns at a position
{
    u8 i;                               // loop counter
    OLED_SetCursor(page, col);          // where the first column goes
    i2c_start();                        // one I2C transaction for all columns
    i2c_write(OLED_ADDRESS << 1);       // OLED address + write
    i2c_write(OLED_DATA);               // control byte: data follows
    for (i = 0; i < n; i++)
        {
         i2c_write(data[i]);
        } // each byte = 8 vertical pixels
    i2c_stop();                         // done
}

static const u8 bigFull[2][16] =                  // 16x16 bitmap: page 2 row then page 3 row, bit0 = top pixel
{
    {0x7C,0xFE,0xFF,0xFF,0xFF,0xFF,0xFE,0xFC,0xFC,0xFE,0xFF,0xFF,0xFF,0xFF,0xFE,0x7C},
    {0x00,0x00,0x01,0x03,0x07,0x0F,0x1F,0x3F,0x3F,0x1F,0x0F,0x07,0x03,0x01,0x00,0x00}
};
static const u8 bigOutline[2][16] =                  // 16x16 bitmap: page 2 row then page 3 row, bit0 = top pixel
{
    {0x7C,0x82,0x01,0x01,0x01,0x01,0x02,0x04,0x04,0x02,0x01,0x01,0x01,0x01,0x82,0x7C},
    {0x00,0x00,0x01,0x02,0x04,0x08,0x10,0x20,0x20,0x10,0x08,0x04,0x02,0x01,0x00,0x00}
};

void UI_TextRow(u8 page, const char *text)   // like UI_Line but narrower, so the big heart stays visible
{
    char b[ROW_COLS + 1]; u8 i = 0;     // padded copy of the text
    while (i < ROW_COLS && text[i]) { b[i] = text[i]; i++; } // copy up to 15 characters
    while (i < ROW_COLS) { b[i++] = ' '; } // pad with spaces to erase old text
    b[ROW_COLS] = 0;                    // end of text
    OLED_SetCursor(page, 0);            // start of this row
    OLED_WriteString(b);                // draw it (stops at column 90)
}

void UI_Heart(u8 style)                 // big beating heart next to the heart-rate reading
{
    static const u8 blank[16] = {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0}; // erase pattern
    const u8 *top, *bottom;             // bitmap for page 2 and page 3
    if (style == HEART_FILLED)       { top = bigFull[0];    bottom = bigFull[1]; }    // beat "on": solid
    else if (style == HEART_OUTLINE) { top = bigOutline[0]; bottom = bigOutline[1]; } // beat "off" or measuring: outline
    else                             { top = blank;         bottom = blank; }         // no finger: nothing
    UI_DrawBytes(BIG_HEART_PAGE,     BIG_HEART_COL, top,    16); // upper 8 pixel rows
    UI_DrawBytes(BIG_HEART_PAGE + 1, BIG_HEART_COL, bottom, 16); // lower 8 pixel rows
}
