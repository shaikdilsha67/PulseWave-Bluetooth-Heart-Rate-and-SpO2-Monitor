/* ===== max30102.h : MAX30102 pulse oximeter sensor driver (I2C) ===== */
#ifndef PW_MAX30102_H                       // header guard: stops this file being included twice
#define PW_MAX30102_H                       // header guard name
#include "types.h"                          // use: project integer types (u8, u16, u32, s32 ...)
u8   Max30102_ReadPartId(void);                 // should be 0x15
u8   Max30102_Init(void);                       // 1 = sensor found and configured
void Max30102_FlushFifo(void);                  // empty the FIFO (use after pauses)
u8   Max30102_SamplesAvailable(void);           // samples waiting in the FIFO (0..31)
void Max30102_ReadSample(u32 *red, u32 *ir);    // read one RED+IR sample (18-bit each)
#endif                                      // end of header guard
