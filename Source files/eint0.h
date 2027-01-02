/* ===== eint0.h : EINT0 push-button interrupt: only sets a flag for the main loop ===== */
#ifndef PW_EINT0_H                          // header guard: stops this file being included twice
#define PW_EINT0_H                          // header guard name
#include "types.h"                          // use: project integer types (u8, u16, u32, s32 ...)
void Eint0_Init(void);                  // P0.16 as EINT0, falling edge, VIC slot 0
u8   Eint0_TakeRequest(void);           // returns 1 once per press and clears the flag
void Eint0_ClearRequest(void);          // drop any pending request (used after the menu)
#endif                                      // end of header guard
