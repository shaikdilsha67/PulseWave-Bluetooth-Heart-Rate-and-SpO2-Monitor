/* ===== status.c : LOW / NORMAL / HIGH classification and the 3-in-a-row alert rule ===== */
#include "status.h"                         // use: LOW / NORMAL / HIGH classification and alert logic
#include "config.h"                         // use: all project settings and constants
#include "types.h"

static u8 abnormalCount = 0;            // consecutive abnormal valid readings

Status_t Status_ClassifyHr(u32 bpm, const Setpoints *sp)  // heart rate -> LOW / NORMAL / HIGH
{
    if (bpm < sp->hrLow)  { return ST_LOW; }   // below low set point
    if (bpm > sp->hrHigh) { return ST_HIGH; }  // above high set point
    return ST_NORMAL;                          // exactly on a set point is NORMAL (TC09)
}

Status_t Status_ClassifySpo2(u32 spo2, const Setpoints *sp)  // SpO2 -> LOW / NORMAL
{
    if (spo2 < sp->spo2Low) { return ST_LOW; } // below low set point
    return ST_NORMAL;                          // 94 and above is NORMAL
}

const char* Status_Text(Status_t s)         // status as text
{
    if (s == ST_LOW)  { return "LOW"; }        // text for display / Bluetooth
    if (s == ST_HIGH) { return "HIGH"; }    // HIGH text
    return "NORMAL";                        // NORMAL text
}

void Status_AlertReset(void)                // clear the abnormal-reading counter
{
    abnormalCount = 0;                         // forget history
}

u8 Status_AlertUpdate(u8 abnormal)          // count abnormal readings; 1 = alert on
{
    if (abnormal)                              // LOW or HIGH reading
    {
        if (abnormalCount < 255) { abnormalCount++; } // count it
    }
    else { abnormalCount = 0; }                // one normal reading clears it (TC11, TC12)
    return (u8)(abnormalCount >= PW_ALERT_COUNT); // alert only after N in a row (TC10)
}
