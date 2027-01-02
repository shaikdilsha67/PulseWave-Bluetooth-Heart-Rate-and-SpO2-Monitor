/* ===== keypad.c : debounced 4x4 keypad on top of the kpm driver ===== */
#include "keypad.h"                         // use: keypad reading
#include "config.h"                         // use: all project settings and constants
#include "timer.h"                          // use: 1 ms time base
#include "delay.h"                      // delay_ms()
#include "kpm.h"                        // your driver: InitKPM, ColScan, KeyScan

static const char keyMap[] = PW_KEYMAP; // key number (1..16) -> character

void Keypad_Init(void)                      // prepare the keypad rows and columns
{
    InitKPM();                          // rows = outputs (low), columns = inputs
}

char Keypad_GetKey(void)                         // return one debounced key character, or 0 if none
{
    u32 k;                              // key number 1..16 from your driver
    u32 t0;                             // start time for the release time-out
    if (ColScan()) { return 0; }        // ColScan()==1 -> every column high -> no key down
    delay_ms(PW_KEY_DEBOUNCE_MS);       // wait out contact bounce
    if (ColScan()) { return 0; }        // it was only a glitch
    k = KeyScan();                      // key is down, so this returns at once
    t0 = Timer_Millis();                // note the time
    while (!ColScan() && ((Timer_Millis() - t0) < 2000)) { } // wait for release (max 2 s)
    delay_ms(PW_KEY_DEBOUNCE_MS);       // debounce the release
    if (k < 1 || k > 16) { return 0; }  // safety check
    return keyMap[k - 1];               // one character per press
}
