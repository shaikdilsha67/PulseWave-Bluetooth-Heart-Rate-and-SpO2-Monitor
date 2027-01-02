//spi.c
#include <LPC21xx.h>
#include "types.h"
#include "spi_defines.h"

void Init_SPI0(void)
{
  //Cfg p0.4,p0.5,p0.6 as
  //sck0,miso0,mosi0,pins
  PINSEL0&=~((3<<8)|(3<<10)|(3<<12));
  PINSEL0|=SCK0_PIN|MISO0_PIN|MOSI0_PIN;

        //cfg spi for Master, Mode 3,MSBF def
        S0SPCR=(1<<MSTR_BIT)|(1<<CPHA_BIT)|(1<<CPOL_BIT);
        //cfg spi for speed
        S0SPCCR=SPI_DIVIDER;
  //Put CS in high as gpio out
  IOSET0=1<<CS_PIN;
  IODIR0|=1<<CS_PIN;

}

u8 SPI0(u8 sByte)
{
        S0SPDR=sByte;
        while(((S0SPSR>>SPIF_BIT)&1)==0);
        return S0SPDR;
}
