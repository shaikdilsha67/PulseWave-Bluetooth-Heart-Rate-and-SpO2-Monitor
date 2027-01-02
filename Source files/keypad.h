/* ===== keypad.h : debounced 4x4 keypad on top of the kpm driver ===== */
#ifndef PW_KEYPAD_H                         // header guard: stops this file being included twice
#define PW_KEYPAD_H                         // header guard name
#include "types.h"                          // use: project integer types (u8, u16, u32, s32 ...)
void Keypad_Init(void);                 // set up rows/columns
char Keypad_GetKey(void);               // 0 if no key, else '0'-'9','A'-'D','*','#' (debounced, once per press)
#endif                                      // end of header guard
