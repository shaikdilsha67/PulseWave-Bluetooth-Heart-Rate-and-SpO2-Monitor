/* ===== config_menu.h : keypad menu: change set points and the RTC (opened by the EINT0 button) ===== */
#ifndef PW_CONFIG_MENU_H                    // header guard: stops this file being included twice
#define PW_CONFIG_MENU_H                    // header guard name
void ConfigMenu_Run(void);              // blocking keypad menu; returns when the user presses C (Exit)
#endif                                      // end of header guard
