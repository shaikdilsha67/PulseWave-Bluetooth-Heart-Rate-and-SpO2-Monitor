/* ===== hc05.h : HC-05 Bluetooth module on UART0 ===== */
#ifndef PW_HC05_H                           // header guard: stops this file being included twice
#define PW_HC05_H                           // header guard name
void Hc05_Init(void);                   // UART0 9600 8N1
void Hc05_SendLine(const char *line);   // send a text line (caller supplies \r\n)
#endif                                      // end of header guard
