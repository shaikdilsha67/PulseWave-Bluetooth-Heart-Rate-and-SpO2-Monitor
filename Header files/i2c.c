//i2c.c
#include <LPC21xx.h>
#include "i2c_defines.h"
#include "types.h"
void init_i2c(void)
{
  //Configure I/O pin for SCL & SDA functions
        PINSEL0&=~((3<<(3*2))|(3<<(2*2)));
  //PINSEL0|=SCL_PIN_FUNC|SDA_PIN_FUNC;
    PINSEL0|=(1<<(2*2))|(1<<(3*2));
        //Configure Speed for I2C
         //Using I2CSCLL
         I2SCLL=DIVIDER;
   //& I2CSCLH
         I2SCLH=DIVIDER;
        //I2C Peripheral Enable for Communication
         I2CONSET=1<<I2EN_BIT;
}

void i2c_start(void)
{
        // start condition
  I2CONSET=1<<STA_BIT;
        //wait for start bit status
        while(((I2CONSET>>SI_BIT)&1)==0);
        // clear start condition
        I2CONCLR=1<<STAC_BIT;
}

void i2c_restart(void)
{
        // start condition
        I2CONSET=1<<STA_BIT;
        //clr SI_BIT
        I2CONCLR=1<<SIC_BIT;
        //wait for SI bit status
        while(((I2CONSET>>SI_BIT)&1)==0);
        // clear start condition
        I2CONCLR=1<<STAC_BIT;
}
void i2c_write(u8 dat)
{
        //put data into I2DAT
        I2DAT=dat;
        //clr SI_BIT
        I2CONCLR = 1<<SIC_BIT;
        //wait for SI bit status
        while(((I2CONSET>>SI_BIT)&1)==0);
}
/*
u8 i2c_write(u8 dat)
{
    I2DAT = dat;
    I2CONCLR = 1<<SIC_BIT;
    while(((I2CONSET>>SI_BIT)&1)==0);

    if(I2STAT == 0x20 || I2STAT == 0x30)    // SLA+W or data NACK
    {
        I2CONSET = 1<<STO_BIT;
        I2CONCLR = 1<<SIC_BIT;
        while(I2CONSET & (1<<STO_BIT));
        return FALSE;
    }
    return TRUE;
}
*/
void i2c_stop(void)
{
        // issue stop condition
        I2CONSET=1<<STO_BIT;
  // clr SI bit status
        I2CONCLR = 1<<SIC_BIT;
        //stop will cleared automatically
        //wait for stop event to finish
        while(((I2CONSET>>SI_BIT)&1));
}
/*
void i2c_stop(void)
{
    I2CONSET = 1<<STO_BIT;
    I2CONCLR = 1<<SIC_BIT;
    while(I2CONSET & (1<<STO_BIT));   // cleared by hardware once STOP is sent
}
*/
u8 i2c_nack(void)
{
        //Assert Not of Ack(NACK)
        I2CONCLR = 1<<AAC_BIT;
  //initiate event operation
  I2CONCLR = 1<<SIC_BIT;
        //wait until status
        while(((I2CONSET>>SI_BIT)&1)==0);
        //read & return recvd byte
        return I2DAT;
}

u8 i2c_mack(void)
{
        //Assert Ack(MACK)
        I2CONSET = 1<<AA_BIT;
  //initiate event operation
  I2CONCLR = 1<<SIC_BIT;
        //wait until status
        while(((I2CONSET>>SI_BIT)&1)==0);
        //clr AAC_BIT
        I2CONCLR=1<<AAC_BIT;
        //read & return recvd byte
        return I2DAT;
}

/*
u8 i2c_device_detect(u8 sa)
{
        u8 status;
        i2c_start();
        i2c_write(sa<<1);//SA+W
        if(I2STAT==0x18)
                status=TRUE;
        else
                status=FALSE;
        i2c_stop();
        return status;
}
*/
volatile u8 last_status;

u8 i2c_device_detect(u8 sa)
{
    u8 status;
    i2c_start();
    i2c_write(sa<<1);
    last_status = I2STAT;        // 0x18 = ACK, 0x20 = NACK
    status = (last_status == 0x18) ? TRUE : FALSE;
    i2c_stop();
    return status;
}
