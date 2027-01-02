/* ===== buzzer_led.h : buzzer and LED alert pins ===== */
#ifndef PW_BUZZER_LED_H                     // header guard: stops this file being included twice
#define PW_BUZZER_LED_H                     // header guard name
#include "types.h"                          // use: project integer types (u8, u16, u32, s32 ...)
void BuzzerLed_Init(void);              // pins as outputs, alert off
void BuzzerLed_Set(u8 on);              // 1 = buzzer + LED on, 0 = off
#endif                                      // end of header guard
