/* ===== setpoints.c : alert limits kept in EEPROM with marker + checksum ===== */
#include "setpoints.h"                      // use: alert limits stored in EEPROM
#include "config.h"                         // use: all project settings and constants
#include "at25lc512.h"                      // use: EEPROM access (wear-safe write)

static Setpoints sp;                    // active set points

static u8 Calc_Checksum(u8 marker, const Setpoints *s)  // 8-bit sum used to detect corrupt EEPROM data
{
    return (u8)(marker + s->hrLow + s->hrHigh + s->spo2Low); // simple 8-bit sum
}

static u8 Values_Ok(const Setpoints *s)     // 1 if all set points are in range and in order
{
    if (s->hrLow < PW_HR_SET_MIN || s->hrLow > PW_HR_SET_MAX) { return 0; }       // HR low range
    if (s->hrHigh < PW_HR_SET_MIN || s->hrHigh > PW_HR_SET_MAX) { return 0; }     // HR high range
    if (s->hrLow >= s->hrHigh) { return 0; }                                      // low must be below high
    if (s->spo2Low < PW_SPO2_SET_MIN || s->spo2Low > PW_SPO2_SET_MAX) { return 0; } // SpO2 range
    return 1;                               // all checks passed
}

static void Save_All(void)                  // write all set points to the EEPROM (changed bytes only)
{
    At25_WriteIfChanged(PW_EE_ADDR_HR_LOW,   sp.hrLow);    // only changed bytes are written
    At25_WriteIfChanged(PW_EE_ADDR_HR_HIGH,  sp.hrHigh);  // save HR high
    At25_WriteIfChanged(PW_EE_ADDR_SPO2_LOW, sp.spo2Low);  // save SpO2 low
    At25_WriteIfChanged(PW_EE_ADDR_CHECKSUM, Calc_Checksum(PW_EE_MARKER, &sp));  // save the checksum
    At25_WriteIfChanged(PW_EE_ADDR_MARKER,   PW_EE_MARKER); // marker last: data is complete
}

u8 Setpoints_StoredValid(void)              // 1 if the EEPROM content is valid
{
    Setpoints t; u8 marker, chk;        // values read back
    marker = At25_Read(PW_EE_ADDR_MARKER);       // validity marker
    t.hrLow   = At25_Read(PW_EE_ADDR_HR_LOW);    // stored values
    t.hrHigh  = At25_Read(PW_EE_ADDR_HR_HIGH);  // read HR high
    t.spo2Low = At25_Read(PW_EE_ADDR_SPO2_LOW);  // read SpO2 low
    chk       = At25_Read(PW_EE_ADDR_CHECKSUM);  // stored checksum
    return (u8)(marker == PW_EE_MARKER && chk == Calc_Checksum(marker, &t) && Values_Ok(&t));  // valid only if marker, checksum and ranges are all good
}

u8 Setpoints_Load(void)                     // load set points (EEPROM or defaults)
{
    Setpoints t;                        // candidate values
    if (Setpoints_StoredValid())        // marker, checksum and ranges all fine
    {
        t.hrLow   = At25_Read(PW_EE_ADDR_HR_LOW);    // use stored values (TC14)
        t.hrHigh  = At25_Read(PW_EE_ADDR_HR_HIGH);  // read HR high
        t.spo2Low = At25_Read(PW_EE_ADDR_SPO2_LOW);  // read SpO2 low
        sp = t;                             // use the loaded values
        return 1;                       // restored from EEPROM
    }
    else                                // blank or corrupt EEPROM (TC13, TC15)
    {
        sp.hrLow = PW_DEF_HR_LOW; sp.hrHigh = PW_DEF_HR_HIGH; sp.spo2Low = PW_DEF_SPO2_LOW; // factory defaults
        Save_All();                     // and write them back
    }
    return 0;                           // defaults were used
}

const Setpoints* Setpoints_Get(void)        // pointer to the active set points
{
    return &sp;                             // give out the address of the active values
}

SpResult Setpoints_Set(SpItem item, u32 value)  // validate, apply and save one set point
{
    Setpoints t = sp;                   // work on a copy so a rejected value changes nothing
    if (value > 255) { return SP_ERR_RANGE; } // cannot fit a byte
    if (item == SP_HR_LOW)       { t.hrLow   = (u8)value; }  // apply to copy
    else if (item == SP_HR_HIGH) { t.hrHigh  = (u8)value; }  // new HR high
    else                         { t.spo2Low = (u8)value; }  // new SpO2 low
    if (item == SP_SPO2_LOW)             // SpO2 only needs a range check
    {
        if (t.spo2Low < PW_SPO2_SET_MIN || t.spo2Low > PW_SPO2_SET_MAX) { return SP_ERR_RANGE; }  // SpO2 limit must be in range
    }
    else                                 // heart-rate items
    {
        u8 v = (item == SP_HR_LOW) ? t.hrLow : t.hrHigh; // the value being set
        if (v < PW_HR_SET_MIN || v > PW_HR_SET_MAX) { return SP_ERR_RANGE; } // range (TC27)
        if (t.hrLow >= t.hrHigh) { return SP_ERR_ORDER; }                    // low >= high (TC28)
    }
    sp = t;                              // accept (TC26)
    Save_All();                          // persist, writes only changed bytes
    return SP_OK;                           // accepted
}
