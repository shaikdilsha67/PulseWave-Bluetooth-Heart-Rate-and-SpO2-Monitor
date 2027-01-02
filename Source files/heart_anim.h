/* ===== heart_anim.h : non-blocking "lub-dub" heart animation shown while measuring ===== */
#ifndef PW_HEART_ANIM_H                     // header guard: stops this file being included twice
#define PW_HEART_ANIM_H                     // header guard name
#include "types.h"                          // use: project integer types (u8, u32 ...)

#define HA_OFF       0                  // no heart on the screen
#define HA_MEASURING 1                  // finger on, no valid reading yet: beat at a default rate
#define HA_BEATING   2                  // valid reading: beat at the measured BPM

void HeartAnim_Init(void);                  // reset the animation state (draws nothing)
void HeartAnim_Set(u8 mode, u32 bpm);       // choose the mode; bpm is used only in HA_BEATING
void HeartAnim_Tick(void);                  // call on every pass of the main loop (never blocks)
#endif
