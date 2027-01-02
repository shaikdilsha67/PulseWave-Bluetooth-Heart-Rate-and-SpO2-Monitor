/* ===== max30102.c : MAX30102 pulse oximeter sensor driver (I2C) ===== */
#include "max30102.h"                       // use: pulse oximeter sensor driver
#include "config.h"                         // use: all project settings and constants
#include "i2c.h"                        // your I2C driver
#include "delay.h"                          // use: delay_ms() busy-wait delay

#define REG_FIFO_WR   0x04              // FIFO write pointer
#define REG_FIFO_OVF  0x05              // FIFO overflow counter
#define REG_FIFO_RD   0x06              // FIFO read pointer
#define REG_FIFO_DATA 0x07              // FIFO data port
#define REG_FIFO_CFG  0x08              // sample averaging, rollover
#define REG_MODE      0x09              // mode control / reset
#define REG_SPO2_CFG  0x0A              // ADC range, sample rate, pulse width
#define REG_LED1_PA   0x0C              // RED LED current
#define REG_LED2_PA   0x0D              // IR LED current
#define REG_PART_ID   0xFF              // part id register
#define PART_ID_VALUE 0x15              // MAX30102 id

static void Reg_Write(u8 reg, u8 val)       // write one MAX30102 register over I2C
{
    i2c_start();                        // START
    i2c_write(PW_MAX30102_ADDR << 1);   // address + write
    i2c_write(reg);                     // register pointer
    i2c_write(val);                     // value
    i2c_stop();                         // STOP
}

static u8 Reg_Read(u8 reg)                  // read one MAX30102 register over I2C
{
    u8 v;                               // received byte
    i2c_start();                        // START
    i2c_write(PW_MAX30102_ADDR << 1);   // address + write
    i2c_write(reg);                     // register pointer
    i2c_restart();                      // repeated START
    i2c_write((PW_MAX30102_ADDR << 1) | 1); // address + read
    v = i2c_nack();                     // read one byte, answer NACK
    i2c_stop();                         // STOP
    return v;                               // give the register value back
}

u8 Max30102_ReadPartId(void)                // read the sensor identity (should be 0x15)
{
    return Reg_Read(REG_PART_ID);       // read id register
}

void Max30102_FlushFifo(void)               // empty the sensor sample buffer
{
    Reg_Write(REG_FIFO_WR, 0);          // write pointer = 0
    Reg_Write(REG_FIFO_OVF, 0);         // overflow counter = 0
    Reg_Write(REG_FIFO_RD, 0);          // read pointer = 0
}

u8 Max30102_Init(void)                      // check, reset and configure the sensor
{
    if (Max30102_ReadPartId() != PART_ID_VALUE) { return 0; } // sensor missing / bus fault
    Reg_Write(REG_MODE, 0x40);          // soft reset
    delay_ms(10);                       // reset bit clears itself
    Reg_Write(REG_FIFO_CFG, 0x50);      // average 4 samples, rollover on
    Reg_Write(REG_SPO2_CFG, 0x2B);      // 4096 nA range, 200 sps, 411 us (18-bit)
    Reg_Write(REG_LED1_PA, PW_LED_CURRENT); // RED current
    Reg_Write(REG_LED2_PA, PW_LED_CURRENT); // IR current
    Max30102_FlushFifo();               // start with an empty FIFO
    Reg_Write(REG_MODE, 0x03);          // SpO2 mode (RED + IR)
    return 1;                               // sensor is ready
}

u8 Max30102_SamplesAvailable(void)          // count samples waiting in the sensor buffer
{
    u8 wr = Reg_Read(REG_FIFO_WR);      // where the sensor writes next
    u8 rd = Reg_Read(REG_FIFO_RD);      // where we read next
    return (u8)((wr - rd) & 0x1F);      // 32-deep circular buffer
}

void Max30102_ReadSample(u32 *red, u32 *ir)  // read one RED + IR sample
{
    u8 b[6]; u8 i;                      // 3 bytes RED + 3 bytes IR
    i2c_start();                        // START
    i2c_write(PW_MAX30102_ADDR << 1);   // address + write
    i2c_write(REG_FIFO_DATA);           // point at FIFO data port
    i2c_restart();                      // repeated START
    i2c_write((PW_MAX30102_ADDR << 1) | 1); // address + read
    for (i = 0; i < 5; i++) { b[i] = i2c_mack(); } // first 5 bytes with ACK
    b[5] = i2c_nack();                  // last byte with NACK
    i2c_stop();                         // STOP
    *red = (((u32)b[0] << 16) | ((u32)b[1] << 8) | b[2]) & 0x3FFFF; // 18-bit RED
    *ir  = (((u32)b[3] << 16) | ((u32)b[4] << 8) | b[5]) & 0x3FFFF; // 18-bit IR
}
