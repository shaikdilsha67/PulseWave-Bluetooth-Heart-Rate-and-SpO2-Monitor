/* ===== setpoints.h : alert limits kept in EEPROM with marker + checksum ===== */
#ifndef PW_SETPOINTS_H                      // header guard: stops this file being included twice
#define PW_SETPOINTS_H                      // header guard name
#include "types.h"                          // use: project integer types (u8, u16, u32, s32 ...)

typedef struct { u8 hrLow; u8 hrHigh; u8 spo2Low; } Setpoints;  // the three alert limits

typedef enum { SP_HR_LOW = 0, SP_HR_HIGH = 1, SP_SPO2_LOW = 2 } SpItem;  // which set point to change
typedef enum { SP_OK = 0, SP_ERR_RANGE = 1, SP_ERR_ORDER = 2 } SpResult;  // outcome of a set point change

u8               Setpoints_Load(void);                  // 1 = restored from EEPROM, 0 = defaults used (and written back)
const Setpoints* Setpoints_Get(void);                   // active set points (RAM copy)
SpResult         Setpoints_Set(SpItem item, u32 value); // validate, apply, save (only changed bytes)
u8               Setpoints_StoredValid(void);           // 1 if EEPROM marker + checksum are good
#endif                                      // end of header guard
