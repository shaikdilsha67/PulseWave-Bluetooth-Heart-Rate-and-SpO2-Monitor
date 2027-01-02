/* ===== ui.h : OLED helpers: one text row, raw pixels, heart symbol ===== */
#ifndef PW_UI_H                             // header guard: stops this file being included twice
#define PW_UI_H                             // header guard name
#include "types.h"                          // use: project integer types (u8, u16, u32, s32 ...)
#define UI_COLS 21                      // 21 characters of 6 px fit in 128 px
void UI_Line(u8 page, const char *text);// overwrite one 8-px text row (page 0..7), padded with spaces
void UI_ClearAll(void);                 // clear the whole screen
#define HEART_NONE    0                 // erase the heart
#define HEART_OUTLINE 1                 // empty heart
#define HEART_FILLED  2                 // solid heart
void UI_Heart(u8 style);                // draw the big 16x16 heart in the free area right of the readings (rows 2-3)
void UI_TextRow(u8 page, const char *text); // like UI_Line but only 15 characters wide, so the big heart is not erased
void UI_DrawBytes(u8 page, u8 col, const u8 *data, u8 n); // write n vertical pixel columns (8 px tall) at page/col
#endif                                      // end of header guard
