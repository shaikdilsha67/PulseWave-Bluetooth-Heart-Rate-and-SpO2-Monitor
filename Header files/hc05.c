/* ===== hc05.c : HC-05 Bluetooth module on UART0 ===== */
#include "hc05.h"                           // use: Bluetooth module output
#include "types.h"                          // use: project integer types (u8, u16, u32, s32 ...)
#include "uart.h"                       // your UART0 driver

void Hc05_Init(void)                        // start UART0 for the HC-05 Bluetooth module
{
    UART0_Init();                       // P0.0 = TXD0, P0.1 = RXD0, 9600 8N1
}

void Hc05_SendLine(const char *line)        // send one text line to the phone
{
    U0_TxStr((s8 *)line);               // blocking send; unpaired HC-05 simply discards it (TC46)
}
