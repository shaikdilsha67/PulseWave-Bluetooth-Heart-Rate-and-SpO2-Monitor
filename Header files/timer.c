/* ===== timer.c : 1 ms time base using Timer1 ===== */
#include <LPC21xx.h>                    // LPC21xx SFR definitions
#include "timer.h"                          // use: 1 ms time base
#include "config.h"                         // use: all project settings and constants

void Timer_Init(void)                       // start Timer1 as a millisecond counter
{
    T1TCR = 0x02;                       // hold Timer1 in reset
    T1PR  = (PW_PCLK_HZ / 1000UL) - 1;  // prescaler: one TC tick per millisecond
    T1TCR = 0x01;                       // release reset and start counting
}

u32 Timer_Millis(void)                      // milliseconds since start
{
    return T1TC;                        // Timer1 counter = elapsed milliseconds
}
