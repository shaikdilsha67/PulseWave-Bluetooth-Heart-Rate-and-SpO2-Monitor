//oled.c
#include <LPC21xx.h>
#include "types.h"
#include "i2c.h"

#include "oled.h"
#include "oled_font.h"

/*------------------------------------------------
  Send multiple commands in one I2C transaction
------------------------------------------------*/
static void OLED_WriteCommandList(const u8 *commands, u8 length)
{
    u8 i;
    i2c_start();
    i2c_write(OLED_ADDRESS << 1);  // Slave address + Write
    i2c_write(OLED_COMMAND);       // Control byte: 0x00
    for(i = 0; i < length; i++)
    {
        i2c_write(commands[i]);    // Command bytes
    }
    i2c_stop();
}

/*------------------------------------------------
  Start display data transmission
------------------------------------------------*/
static void OLED_DataStart(void)
{
    i2c_start();
    i2c_write(OLED_ADDRESS << 1);  // Slave address + Write
    i2c_write(OLED_DATA);          // Control byte: 0x40
}

/*------------------------------------------------
  Finish display data transmission
------------------------------------------------*/
static void OLED_DataStop(void)
{
    i2c_stop();
}

/*------------------------------------------------
  Initialize SSD1306 OLED
------------------------------------------------*/
void OLED_Init(void)
{
   const u8 init_commands[] =
{
    0xAE,        // Display OFF
    0xD5, 0x80,  // Oscillator frequency
    0xA8, 0x3F,  // MUX ratio (64 rows)
    0xD3, 0x00,  // Display offset
    0x40,        // Start line = 0
    0x8D, 0x14,  // Charge pump ON
    0x20, 0x02,  // Page addressing mode
    0xA1,        // Segment remap
    0xC8,        // COM scan direction
    0xDA, 0x12,  // COM pins for 128x64 (was 0x02)
    0x81, 0x7F,  // Contrast
    0xD9, 0xF1,  // Pre-charge
    0xDB, 0x40,  // VCOMH deselect
    0xA4,        // Follow RAM content
    0xA6,        // Normal display
    0xAF         // Display ON
};
    OLED_WriteCommandList(init_commands,
                          sizeof(init_commands));
}

/*------------------------------------------------
  Set page and column position
------------------------------------------------*/
void OLED_SetCursor(u8 page, u8 column)
{
    u8 commands[3];
    if(page >= OLED_PAGES || column >= OLED_WIDTH)
        return;
    commands[0] = 0xB0 | page;
    commands[1] = 0x00 | (column & 0x0F);
    commands[2] = 0x10 | (column >> 4);
    OLED_WriteCommandList(commands, 3);
}

/*------------------------------------------------
  Clear complete OLED display
------------------------------------------------*/
void OLED_Clear(void)
{
    u8 page;
    u8 column;

    for(page = 0; page < OLED_PAGES; page++)
    {
        OLED_SetCursor(page, 0);
        OLED_DataStart();
        for(column = 0; column < OLED_WIDTH; column++)
        {
            i2c_write(0x00);  // All pixels OFF
        }
        OLED_DataStop();
    }
    OLED_SetCursor(0, 0);
}

/*------------------------------------------------
  Get font index for a character
------------------------------------------------*/
static u8 OLED_GetFontIndex(char ch)
{
    /* Convert lowercase into uppercase */
    if(ch >= 'a' && ch <= 'z')
        ch = ch - 32;

    /* Replace unsupported characters with '?' */
    if(ch < 32 || ch > 90)
        ch = '?';

    return (u8)(ch - 32);
}

/*------------------------------------------------
  Display one character
------------------------------------------------*/
void OLED_WriteChar(char ch)
{
    u8 i;
    u8 index;
    index = OLED_GetFontIndex(ch);
    OLED_DataStart();
    /* Send five font columns */
    for(i = 0; i < 5; i++)
    {
        i2c_write(font5x7[index][i]);
    }
    /* Blank column between characters */
    i2c_write(0x00);
    OLED_DataStop();
}

/*------------------------------------------------
  Display complete string
------------------------------------------------*/
void OLED_WriteString(const char *str)
{
    u8 i;
    u8 index;
    OLED_DataStart();
    while(*str != '\0')
    {
        index = OLED_GetFontIndex(*str);
        for(i = 0; i < 5; i++)
        {
            i2c_write(font5x7[index][i]);
        }
        /* Space between characters */
        i2c_write(0x00);
        str++;
    }
    OLED_DataStop();
}

/*------------------------------------------------
  Display integer number
------------------------------------------------*/
void OLED_WriteNumber(s32 num)
{
    char buffer[12];
    u8 i = 0;
    unsigned long value;
    if(num < 0)
    {
        OLED_WriteChar('-');
        value = (unsigned long)(-(num + 1)) + 1;
    }
    else
    {
        value = (unsigned long)num;
    }
    /* Extract individual digits */
    do
    {
        buffer[i++] = (value % 10) + '0';
        value = value / 10;
    } while(value != 0);
    /* Display digits in correct order */
    while(i > 0)
    {
        OLED_WriteChar(buffer[--i]);
    }
}

/*------------------------------------------------
  Display floating-point number
------------------------------------------------*/
void OLED_WriteFloat(f32 fn, u8 nDP)
{
    u32 n, i;
    if(fn < 0.0)
    {
        OLED_WriteChar('-');
        fn = -fn;
    }
    /* Extract integer portion */
    n = fn;
    OLED_WriteNumber(n);
    OLED_WriteChar('.');
    /* Extract decimal digits */
    fn = fn - n;
    for(i = 0; i < nDP; i++)
    {
        fn = fn * 10;
        n = fn;
        OLED_WriteChar(n + 48);
        fn = fn - n;
    }
}
