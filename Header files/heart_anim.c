/* ===== heart_anim.c : lub-dub heart animation, one small step per call, no delays ===== */
#include "heart_anim.h"                     // use: this module's interface
#include "ui.h"                             // use: UI_Heart() draws the 16x16 heart
#include "timer.h"                          // use: Timer_Millis() 1 ms time base

#define HA_DEFAULT_BPM 70               // beat rate while measuring (no real value yet)
#define HA_MIN_BPM     40               // lowest rate used for the animation
#define HA_MAX_BPM     180              // highest rate used for the animation
#define HA_LUB_MS      100              // first beat: solid heart time
#define HA_GAP_MS      70               // short pause between lub and dub
#define HA_DUB_MS      100              // second beat: solid heart time
#define HA_MIN_REST_MS 60               // shortest rest before the next lub
#define HA_NO_FRAME    0xFF             // "nothing drawn yet" marker

static u8  haMode = HA_OFF;             // current mode
static u8  haStep = 0;                  // 0 = lub, 1 = gap, 2 = dub, 3 = rest
static u8  haLastFrame = HA_NO_FRAME;   // last symbol sent to the OLED
static u32 haStepStartMs = 0;           // time when the current step began
static u32 haPeriodMs = 60000UL / HA_DEFAULT_BPM; // time of one whole beat

static void HeartAnim_Draw(u8 frame)        // send a symbol to the OLED only if it changed
{
    if (frame == haLastFrame) { return; }   // same picture: skip the slow I2C transfer
    UI_Heart(frame);                    // draw solid, outline or blank
    haLastFrame = frame;                // remember what is on the screen
}

static u32 HeartAnim_StepMs(u8 step)        // how long the given step lasts
{
    u32 rest;                           // length of the rest step
    if (step == 0) { return HA_LUB_MS; }    // lub
    if (step == 1) { return HA_GAP_MS; }    // gap
    if (step == 2) { return HA_DUB_MS; }    // dub
    rest = (haPeriodMs > (HA_LUB_MS + HA_GAP_MS + HA_DUB_MS)) ? (haPeriodMs - (HA_LUB_MS + HA_GAP_MS + HA_DUB_MS)) : 0; // rest = beat period minus the three steps
    if (rest < HA_MIN_REST_MS) { rest = HA_MIN_REST_MS; }   // never too short
    return rest;                        // rest step
}

void HeartAnim_Init(void)                   // reset the animation state
{
    haMode = HA_OFF;                    // heart is off
    haStep = 0;                         // start at lub
    haLastFrame = HA_NO_FRAME;          // force a redraw when it turns on
}

void HeartAnim_Set(u8 mode, u32 bpm)        // choose the mode and the beat rate
{
    if (mode == HA_OFF)                 // heart must disappear
    {
        if (haMode != HA_OFF) { UI_Heart(HEART_NONE); }     // erase it once when switching off
        haMode = HA_OFF;                // remember: off
        haLastFrame = HA_NO_FRAME;      // next start draws fresh
        return;                         // nothing else to do
    }
    if (mode == HA_MEASURING || bpm == 0) { bpm = HA_DEFAULT_BPM; } // no real value yet: default rate
    if (bpm < HA_MIN_BPM) { bpm = HA_MIN_BPM; }         // keep the animation reasonable
    if (bpm > HA_MAX_BPM) { bpm = HA_MAX_BPM; }         // keep the animation reasonable
    haPeriodMs = 60000UL / bpm;         // one beat takes 60000 / BPM milliseconds
    if (haMode == HA_OFF)               // turning on from off: start a new beat now
    {
        haStep = 0;                     // begin with lub
        haStepStartMs = Timer_Millis(); // step starts now
        haLastFrame = HA_NO_FRAME;      // force the first draw
        HeartAnim_Draw(HEART_FILLED);   // show the heart at once
    }
    haMode = mode;                      // store the new mode (rate changes smoothly, beat not restarted)
}

void HeartAnim_Tick(void)                   // advance the animation when a step has finished
{
    u32 now, dur;                       // current time, length of the current step
    if (haMode == HA_OFF) { return; }   // nothing to animate
    now = Timer_Millis();               // read the 1 ms clock
    dur = HeartAnim_StepMs(haStep);     // how long this step lasts
    if ((now - haStepStartMs) < dur) { return; }    // step not finished yet
    haStepStartMs += dur;               // next step starts exactly when this one ended (no drift)
    if ((now - haStepStartMs) > 500UL) { haStepStartMs = now; } // after a long pause (menu, slow loop) do not rush through steps
    haStep = (u8)((haStep + 1) & 3);    // 0 -> 1 -> 2 -> 3 -> 0
    HeartAnim_Draw((haStep == 0 || haStep == 2) ? HEART_FILLED : HEART_OUTLINE); // lub and dub solid, gap and rest outline
}
