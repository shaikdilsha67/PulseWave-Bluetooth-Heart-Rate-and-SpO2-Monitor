/* ===== main.c : program start ===== */
#include "config.h"                         // use: all project settings and constants
#include "pulsewave_app.h"                  // use: main application
int main(void)                              // program entry point
{
    App_Run();                              // normal firmware, never returns
    return 0;                               // never reached
}
