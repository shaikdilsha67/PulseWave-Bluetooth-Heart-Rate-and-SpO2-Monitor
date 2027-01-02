/* ===== buzzer_led.c : buzzer and LED alert pins ===== */
#include <LPC21xx.h>                        // use: LPC21xx hardware register names
#include "buzzer_led.h"                     // use: buzzer and LED alert
#include "config.h"                         // use: all project settings and constants

#define ALERT_MASK ((1UL << PW_BUZZER_PIN) | (1UL << PW_LED_PIN)) // both alert pins

void BuzzerLed_Init(void)                   // configure the buzzer and LED pins as outputs
{
    IOCLR0 = ALERT_MASK;                // make sure outputs start low
    IODIR0 |= ALERT_MASK;               // buzzer and LED pins become outputs
}

void BuzzerLed_Set(u8 on)                   // switch buzzer and LED on or off together
{
    if (on) { IOSET0 = ALERT_MASK; }    // drive both pins high
    else    { IOCLR0 = ALERT_MASK; }    // drive both pins low
}
