/* ===== open_screen.h : animated start-up screen (ECG sweep, typed title, system check) ===== */
#ifndef PW_OPEN_SCREEN_H                    // header guard: stops this file being included twice
#define PW_OPEN_SCREEN_H                    // header guard name
#include "types.h"                          // use: project integer types (u8, u16, u32, s32 ...)

typedef struct                              // result record of the algorithm
{
    u8 sensorOk;                        // 1 = MAX30102 answered
    u8 spFromEeprom;                    // 1 = set points restored from EEPROM, 0 = defaults
    u8 hrLow, hrHigh, spo2Low;          // active set points to show
} OpenScreenInfo;                           // end of the info record

void OpenScreen_Play(const OpenScreenInfo *info);  // blocking, about 4.5 s; draws only, touches no other module
#endif                                      // end of header guard
