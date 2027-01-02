/* ===== main.c : program start ===== */
#include "config.h"                         // use: all project settings and constants
#include "pulsewave_app.h"                  // use: main application
#if PW_SELFTEST                             // build the bench self-test version?
#include "selftest.h"                       // use: bench self-tests
#endif                                      // end of the conditional block

int main(void)                              // program entry point
{
    /* Make sure your existing PLL/clock init has already run (CCLK 60 MHz, PCLK 15 MHz),
       e.g. from your startup code or by calling it here. */
#if PW_SELFTEST                             // build the bench self-test version?
    SelfTest_Run();                     // bench tests, never returns
#else                                       // otherwise build the normal firmware
    App_Run();                          // normal firmware, never returns
#endif                                      // end of the conditional block
    return 0;                               // never reached
}
