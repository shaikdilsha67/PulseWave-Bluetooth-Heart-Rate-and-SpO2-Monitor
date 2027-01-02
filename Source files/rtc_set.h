/* ===== rtc_set.h : validate and set the RTC date and time, and format them as text ===== */
#ifndef PW_RTC_SET_H                        // header guard: stops this file being included twice
#define PW_RTC_SET_H                        // header guard name
#include "types.h"                          // use: project integer types (u8, u16, u32, s32 ...)
typedef enum { RTC_F_HOUR = 0, RTC_F_MIN, RTC_F_SEC, RTC_F_DATE, RTC_F_MONTH, RTC_F_YEAR, RTC_F_DOW } RtcField;  // the seven RTC fields

u8   RtcSet_IsLeap(u32 year);                       // 1 if leap year
u8   RtcSet_DaysInMonth(u32 month, u32 year);       // 28..31
u8   RtcSet_MaxDigits(RtcField f);                  // digits allowed when typing the field
u8   RtcSet_Apply(RtcField f, u32 value);           // validate + write to RTC; 1 = accepted, 0 = rejected
u32  RtcSet_GetField(RtcField f);                   // current value (day of week returned as 1..7)
void RtcSet_FormatDate(char *out);                  // "DD/MM/YYYY MON"
void RtcSet_FormatTime(char *out);                  // "HH:MM:SS"
#endif                                      // end of header guard
