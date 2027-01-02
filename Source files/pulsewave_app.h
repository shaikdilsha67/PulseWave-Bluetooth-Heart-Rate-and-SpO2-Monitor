/* ===== pulsewave_app.h : application: start-up, measuring loop, display, alerts, Bluetooth, menu ===== */
#ifndef PW_APP_H                            // header guard: stops this file being included twice
#define PW_APP_H                            // header guard name
void App_InitHardware(void);            // initialise every peripheral (also used by the self-tests)
void App_Run(void);                     // initialise, show splash, then run forever
#endif                                      // end of header guard
