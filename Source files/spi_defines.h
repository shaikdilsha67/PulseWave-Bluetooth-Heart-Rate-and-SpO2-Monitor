//spi_defines.h

#define FOSC 12000000
#define CCLK (FOSC*5)
#define PCLK (CCLK/4)
#define SPI_DIVIDER 14

//defines for SxSPCR sfr
#define CPHA_BIT 3
#define CPOL_BIT 4
#define MSTR_BIT 5

//defines for SxSPSR sfr
#define SPIF_BIT 7

#define SCK0_PIN  0x00000100
#define MISO0_PIN 0x00000400
#define MOSI0_PIN 0x00001000
#define CS_PIN    7//@p0.7
