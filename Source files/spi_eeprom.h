//spi_eeprom.h
#include "types.h"
void spi_eeprom_bytewrite(u16 wBufAddr,
                                u8 wByte);
u8   spi_eeprom_byteread(u16 rBuffAddr);

void spi_eeprom_cmd(u8 cmdByte);
