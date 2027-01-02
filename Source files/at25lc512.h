/* ===== at25lc512.h : EEPROM wrapper: reads a byte, writes only when the value changed ===== */
#ifndef PW_AT25LC512_H                      // header guard: stops this file being included twice
#define PW_AT25LC512_H                      // header guard name
#include "types.h"                          // use: project integer types (u8, u16, u32, s32 ...)
void At25_Init(void);                           // start SPI0
u8   At25_Read(u16 addr);                       // read one byte
u8   At25_WriteIfChanged(u16 addr, u8 value);   // write only if different (limits wear); 1 = wrote
#endif                                      // end of header guard
