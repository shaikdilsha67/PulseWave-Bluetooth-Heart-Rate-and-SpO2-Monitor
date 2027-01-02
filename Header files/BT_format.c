/* ===== bt_format.c : builds the text line sent over Bluetooth ===== */
#include "bt_format.h"                      // use: Bluetooth text line builder
#include "text_util.h"                      // use: small text-building helpers

u32 Bt_FormatReading(char *buf, u32 hr, Status_t hrSt, u32 spo2, Status_t spoSt)  // build the Bluetooth text line for a valid reading
{
    char *p = buf;                      // write pointer
    p = Txt_Str(p, "HR: ");             // "HR: 78 BPM (NORMAL) | SPO2: 98 % (NORMAL)\r\n"
    p = Txt_U32(p, hr);                     // append the heart-rate number
    p = Txt_Str(p, " BPM (");               // append the unit and an opening bracket
    p = Txt_Str(p, Status_Text(hrSt));      // append LOW / NORMAL / HIGH for heart rate
    p = Txt_Str(p, ") | SPO2: ");           // close the bracket, add separator and SpO2 label
    p = Txt_U32(p, spo2);                   // append the SpO2 number
    p = Txt_Str(p, " % (");                 // append percent sign and opening bracket
    p = Txt_Str(p, Status_Text(spoSt));     // append LOW / NORMAL for SpO2
    p = Txt_Str(p, ")\r\n");            // line ending the phone app needs (TC41)
    return (u32)(p - buf);                  // length of the finished line
}

u32 Bt_FormatNoFinger(char *buf)            // build the "No finger" Bluetooth line
{
    char *p = Txt_Str(buf, "No finger\r\n"); // idle marker for the log (TC03)
    return (u32)(p - buf);                  // length of the finished line
}
