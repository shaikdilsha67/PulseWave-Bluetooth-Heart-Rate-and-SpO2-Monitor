/* ===== bt_format.h : builds the text line sent over Bluetooth ===== */
#ifndef PW_BT_FORMAT_H                      // header guard: stops this file being included twice
#define PW_BT_FORMAT_H                      // header guard name
#include "types.h"                          // use: project integer types (u8, u16, u32, s32 ...)
#include "status.h"                         // use: LOW / NORMAL / HIGH classification and alert logic
/* buf must hold at least 64 bytes. Return value = text length. */
u32 Bt_FormatReading(char *buf, u32 hr, Status_t hrSt, u32 spo2, Status_t spoSt);  // build the Bluetooth text line for a valid reading
u32 Bt_FormatNoFinger(char *buf);           // build the "No finger" Bluetooth line
#endif                                      // end of header guard
