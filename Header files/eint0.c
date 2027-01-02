/* ===== eint0.c : EINT0 push-button interrupt: only sets a flag for the main loop ===== */
#include <LPC21xx.h>                        // use: LPC21xx hardware register names
#include "eint0.h"                          // use: menu button interrupt
#include "timer.h"                          // use: 1 ms time base
#include "config.h"                         // use: all project settings and constants

static volatile u8  cfgRequest = 0;     // set by the ISR, cleared by the main loop
static volatile u32 lastIsrMs  = 0;     // time of the last accepted press

__irq void Eint0_Isr(void)                  // interrupt routine of the EINT0 button (only sets a flag)
{
    u32 now = Timer_Millis();           // current time in ms
    if ((now - lastIsrMs) >= PW_EINT_LOCKOUT_MS) // ignore contact bounce (TC17)
    {
        cfgRequest = 1;                 // the ISR ONLY sets a flag (TC16)
        lastIsrMs  = now;               // remember when
    }
    EXTINT = 0x01;                      // clear the EINT0 interrupt flag
    VICVectAddr = 0;                    // tell the VIC the ISR is finished
}

void Eint0_Init(void)                       // set up pin P0.16 and the interrupt controller for EINT0
{
    lastIsrMs = Timer_Millis() - PW_EINT_LOCKOUT_MS; // first press is accepted at once
    PINSEL1 &= ~(3UL << 0);             // clear function bits of P0.16
    PINSEL1 |=  (1UL << 0);             // P0.16 = EINT0
    EXTMODE  |=  0x01;                  // edge sensitive
    EXTPOLAR &= ~0x01;                  // falling edge (switch pulls to GND)
    EXTINT = 0x01;                      // clear any stale flag
    VICIntSelect &= ~(1UL << 14);       // EINT0 (channel 14) is an IRQ, not FIQ
    VICVectAddr0 = (u32)Eint0_Isr;      // slot 0 -> our ISR
    VICVectCntl0 = 0x20 | 14;           // enable slot 0 for channel 14
    VICIntEnable = (1UL << 14);         // enable the EINT0 interrupt
}

u8 Eint0_TakeRequest(void)                  // return 1 if the button was pressed, and clear the flag
{
    if (cfgRequest) { cfgRequest = 0; return 1; } // report and clear
    return 0;                           // nothing pending
}

void Eint0_ClearRequest(void)               // throw away any pending button press
{
    cfgRequest = 0;                     // discard pending request
    EXTINT = 0x01;                      // and any latched edge
}
