/* ===== at25lc512.c : EEPROM wrapper: reads a byte, writes only when the value changed ===== */
#include "at25lc512.h"                      // use: EEPROM access (wear-safe write)
#include "spi.h"                        // Init_SPI0
#include "spi_eeprom.h"                 // spi_eeprom_bytewrite / byteread

void At25_Init(void)                        // start the SPI0 bus used by the EEPROM
{
    Init_SPI0();                        // SPI0 master, mode 3, CS on P0.7
}

u8 At25_Read(u16 addr)                      // read one byte from the EEPROM
{
    return spi_eeprom_byteread(addr);   // READ instruction + 16-bit address
}

u8 At25_WriteIfChanged(u16 addr, u8 value)  // write a byte only if it differs (saves EEPROM wear)
{
    if (spi_eeprom_byteread(addr) == value) { return 0; } // already equal -> no wear
    spi_eeprom_bytewrite(addr, value);  // WREN + WRITE + 5 ms wait inside your driver
    return 1;                           // a write happened
}

