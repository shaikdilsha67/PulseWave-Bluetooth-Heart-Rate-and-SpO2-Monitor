//spi_eeprom.c
#include "types.h"
#include "spi_eeprom_defines.h"
#include "spi.h"
#include "spi_defines.h"
#include <LPC21xx.h>
#include "delay.h"

void spi_eeprom_cmd(u8 cmdByte)
{
        //make cs low
        IOCLR0=1<<CS_PIN;
        //spi transfer of WREN/WRDI cmd
        SPI0(cmdByte);
        //make cs hig
        IOSET0=1<<CS_PIN;
}

void spi_eeprom_bytewrite(u16 wBufAddr,
                                u8 wByte)
{
        spi_eeprom_cmd(WREN);
        IOCLR0=1<<CS_PIN;
        SPI0(WRITE);
        SPI0(wBufAddr>>8);
        SPI0(wBufAddr);
        SPI0(wByte);
        IOSET0=1<<CS_PIN;
        delay_ms(5);
        spi_eeprom_cmd(WRDI);
}

u8 spi_eeprom_byteread(u16 rBufAddr)
{
        u8 rByte;
        IOCLR0=1<<CS_PIN;
        SPI0(READ);
        SPI0(rBufAddr>>8);
        SPI0(rBufAddr);
        rByte=SPI0(0x00);
        IOSET0=1<<CS_PIN;
        return rByte;
}
