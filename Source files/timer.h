/* ===== timer.h : 1 ms time base using Timer1 ===== */
#ifndef PW_TIMER_H                          // header guard: stops this file being included twice
#define PW_TIMER_H                          // header guard name
#include "types.h"                          // use: project integer types (u8, u16, u32, s32 ...)
void Timer_Init(void);                  // start Timer1 as a 1 kHz free-running counter
u32  Timer_Millis(void);                // milliseconds since Timer_Init
#endif                                      // end of header guard
