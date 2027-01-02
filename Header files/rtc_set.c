/* ===== rtc_set.c : validate and set the RTC date and time, and format them as text ===== */
#include "rtc_set.h"                        // use: RTC field setting and formatting
#include "rtc.h"                    // your RTC driver (Get/Set...Info)
#include "text_util.h"                      // use: small text-building helpers

static const u8 dim[12] = {31,28,31,30,31,30,31,31,30,31,30,31}; // days per month
static const char *dayName[7] = {"MON","TUE","WED","THU","FRI","SAT","SUN"}; // DOW 0..6 = Mon..Sun

u8 RtcSet_IsLeap(u32 y)                     // 1 if the year is a leap year
{
    return (u8)((((y % 4) == 0) && ((y % 100) != 0)) || ((y % 400) == 0)); // Gregorian rule
}

u8 RtcSet_DaysInMonth(u32 m, u32 y)         // number of days in a month
{
    if (m < 1 || m > 12) { return 31; } // unset RTC (month 0) -> do not block the user
    if (m == 2 && RtcSet_IsLeap(y)) { return 29; } // leap February
    return dim[m - 1];                      // normal days of that month
}

u8 RtcSet_MaxDigits(RtcField f)             // how many digits a field accepts
{
    if (f == RTC_F_YEAR) { return 4; }  // year needs four digits
    if (f == RTC_F_DOW)  { return 1; }  // day of week is one digit
    return 2;                           // everything else two digits
}

u32 RtcSet_GetField(RtcField f)             // read one RTC field
{
    s32 h, mi, s, d, mo, y, w;          // register snapshots
    GetRTCTimeInfo(&h, &mi, &s);        // read time
    GetRTCDateInfo(&d, &mo, &y);        // read date
    GetRTCDay(&w);                      // read day of week
    switch (f)                              // pick the field
    {
        case RTC_F_HOUR:  return (u32)h;    // hour
        case RTC_F_MIN:   return (u32)mi;   // minute
        case RTC_F_SEC:   return (u32)s;    // second
        case RTC_F_DATE:  return (u32)d;    // date
        case RTC_F_MONTH: return (u32)mo;   // month
        case RTC_F_YEAR:  return (u32)y;    // year
        default:          return (u32)(w + 1); // shown to the user as 1..7
    }
}

u8 RtcSet_Apply(RtcField f, u32 v)          // validate a value and write it to the RTC
{
    s32 h, mi, s, d, mo, y, w;          // current values
    GetRTCTimeInfo(&h, &mi, &s);        // read time
    GetRTCDateInfo(&d, &mo, &y);        // read date
    GetRTCDay(&w);                      // read day of week
    switch (f)                              // pick the field
    {
        case RTC_F_HOUR:  if (v > 23) { return 0; } SetRTCTimeInfo(v, (u32)mi, (u32)s); return 1; // 0..23
        case RTC_F_MIN:   if (v > 59) { return 0; } SetRTCTimeInfo((u32)h, v, (u32)s);  return 1; // 0..59
        case RTC_F_SEC:   if (v > 59) { return 0; } SetRTCTimeInfo((u32)h, (u32)mi, v); return 1; // 0..59
        case RTC_F_DATE:                // checked against current month + year (TC36, TC37)
            if (v < 1 || v > RtcSet_DaysInMonth((u32)mo, (u32)y)) { return 0; }  // date must exist in the current month and year
            SetRTCDateInfo(v, (u32)mo, (u32)y); return 1;  // write the new date
        case RTC_F_MONTH:               // reject if the current date would become invalid
            if (v < 1 || v > 12 || (u32)d > RtcSet_DaysInMonth(v, (u32)y)) { return 0; }  // month 1 to 12 and the current date must still exist
            SetRTCDateInfo((u32)d, v, (u32)y); return 1;  // write the new month
        case RTC_F_YEAR:                // 29 Feb only valid in a leap year
            if (v < 2000 || v > 2099 || (u32)d > RtcSet_DaysInMonth((u32)mo, v)) { return 0; }  // year 2000 to 2099 and 29 Feb only in a leap year
            SetRTCDateInfo((u32)d, (u32)mo, v); return 1;  // write the new year
        default:                        // day of week 1..7 (1 = Monday)
            if (v < 1 || v > 7) { return 0; }  // day of week must be 1 to 7
            SetRTCDay(v - 1); return 1;     // store as 0 to 6 (0 = Monday)
    }
}

void RtcSet_FormatDate(char *out)           // text "DD/MM/YYYY DAY"
{
    s32 d, mo, y, w; char *p;           // snapshots + write pointer
    GetRTCDateInfo(&d, &mo, &y);        // read date
    GetRTCDay(&w);                      // read day of week
    p = Txt_U32Pad(out, (u32)d, 2);  *p++ = '/';  // DD/
    p = Txt_U32Pad(p, (u32)mo, 2);   *p++ = '/';  // MM/
    p = Txt_U32Pad(p, (u32)y, 4);    *p++ = ' ';  // YYYY
    Txt_Str(p, (w >= 0 && w <= 6) ? dayName[w] : "---"); // day name (TC35)
}

void RtcSet_FormatTime(char *out)           // text "HH:MM:SS"
{
    s32 h, mi, s; char *p;              // snapshots + write pointer
    GetRTCTimeInfo(&h, &mi, &s);        // read time
    p = Txt_U32Pad(out, (u32)h, 2);  *p++ = ':';  // HH:
    p = Txt_U32Pad(p, (u32)mi, 2);   *p++ = ':';  // MM:
    Txt_U32Pad(p, (u32)s, 2);                     // SS
}
