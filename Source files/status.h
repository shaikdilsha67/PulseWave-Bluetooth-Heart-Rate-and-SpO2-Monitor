/* ===== status.h : LOW / NORMAL / HIGH classification and the 3-in-a-row alert rule ===== */
#ifndef PW_STATUS_H                         // header guard: stops this file being included twice
#define PW_STATUS_H                         // header guard name
#include "types.h"                          // use: project integer types (u8, u16, u32, s32 ...)
#include "setpoints.h"                      // use: alert limits stored in EEPROM

typedef enum { ST_LOW = 0, ST_NORMAL = 1, ST_HIGH = 2 } Status_t;  // classification result

Status_t    Status_ClassifyHr(u32 bpm, const Setpoints *sp);   // LOW / NORMAL / HIGH
Status_t    Status_ClassifySpo2(u32 spo2, const Setpoints *sp);// LOW / NORMAL
const char* Status_Text(Status_t s);                           // "LOW" "NORMAL" "HIGH"
void        Status_AlertReset(void);                           // clear the abnormal counter
u8          Status_AlertUpdate(u8 abnormal);                   // feed one valid reading, returns 1 = alert ON
#endif                                      // end of header guard
