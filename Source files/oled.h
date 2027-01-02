//oledd.h
#ifndef OLED_H
#define OLED_H

#include "types.h"

#define OLED_ADDRESS    0x3C

#define OLED_COMMAND    0x00
#define OLED_DATA       0x40

#define OLED_WIDTH      128
#define OLED_HEIGHT     64
#define OLED_PAGES      8

void OLED_Init(void);
void OLED_Clear(void);

void OLED_SetCursor(u8 page, u8 column);

void OLED_WriteChar(char ch);
void OLED_WriteString(const char *str);

void OLED_WriteNumber(s32 num);
void OLED_WriteFloat(float num, u8 precision);

#endif
