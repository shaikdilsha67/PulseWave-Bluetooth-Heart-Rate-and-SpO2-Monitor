/* ===== hr_spo2_algo.c : heart rate and SpO2 calculation from raw RED/IR samples ===== */
#include <math.h>                       // sqrt, fabs
#include <string.h>                     // memset
#include "hr_spo2.h"                   // use: heart rate and SpO2 algorithm
#include "config.h"                         // use: all project settings and constants

#define MA_LEN 5                        // moving-average length (smoothing)

typedef struct                              // filter state of one LED channel
{
    float dc;                           // slowly tracked DC level
    float ring[MA_LEN];                 // last MA_LEN AC values
    u8    pos;                          // ring write position
} Chan;                                     // end of the channel type

static Chan  chIr, chRed;               // one filter per LED
static float amp;                       // running amplitude of the filtered IR signal
static u8    armed;                     // 1 = signal went clearly negative, next upward zero crossing is a beat
static u32   idx;                       // sample counter (time base: 1 sample = 1/PW_SAMPLE_RATE_HZ s)
static u32   lastPeak;                  // sample index of the previous beat
static u8    havePeak;                  // 1 once the first beat has been seen
static u32   iv[4];                     // last four beat intervals (samples)
static u8    ivCount, ivPos, badCnt;    // fill level, write position, rejected-interval counter
static u32   settle, holdoff;           // samples since finger placed, motion hold-off countdown
static u8    finger, noFingerCnt;       // finger present flag, debounce counter for removal
static float sumIr2, sumRed2, sumDcIr, sumDcRed; // SpO2 window accumulators
static u32   winN;                      // samples in the window
static u8    spo2Ok;                    // 1 = a valid SpO2 value exists
static u32   spo2Val;                   // latest SpO2 percent

static void Soft_Clear(void)            // clear beat + window state but keep the DC trackers
{
    amp = 0.0f; armed = 0;              // beat detector memory
    havePeak = 0; ivCount = 0; ivPos = 0; badCnt = 0; // beat intervals
    sumIr2 = sumRed2 = sumDcIr = sumDcRed = 0.0f; winN = 0; // SpO2 window
    spo2Ok = 0;                         // SpO2 must be recomputed
}

void Algo_Reset(void)                       // forget everything and start fresh
{
    memset(&chIr, 0, sizeof(chIr));     // clear IR filter
    memset(&chRed, 0, sizeof(chRed));   // clear RED filter
    Soft_Clear();                       // clear detector and window
    idx = 0; lastPeak = 0; settle = 0; holdoff = 0; // counters
    finger = 0; noFingerCnt = 0;        // no finger until a strong IR sample arrives
    spo2Val = 0;                        // forget the old SpO2 value
}

static float Chan_Step(Chan *c, float x, float alpha, float *acRaw)  // filter one new sample of one LED channel
{
    float sum = 0.0f; u8 i;             // moving-average sum
    c->dc += alpha * (x - c->dc);       // track the DC level (fast at first, slow later)
    *acRaw = x - c->dc;                 // AC = signal minus DC
    c->ring[c->pos] = *acRaw;           // store in the ring
    c->pos = (u8)((c->pos + 1) % MA_LEN); // advance ring position
    for (i = 0; i < MA_LEN; i++) { sum += c->ring[i]; } // add all
    return sum / MA_LEN;                // smoothed AC
}

static void Add_Interval(u32 n)             // validate a beat interval and store it
{
    u32 sum = 0, mean, diff; u8 i;      // helpers for the consistency check
    if (n < ALGO_IV_MIN || n > ALGO_IV_MAX)    // outside 30..200 BPM
    {
        if (++badCnt >= 3) { ivCount = 0; ivPos = 0; badCnt = 0; } // lost track -> start over
        return;                             // leave early: nothing more to do
    }
    if (ivCount >= 2)                   // enough history to compare
    {
        for (i = 0; i < ivCount; i++) { sum += iv[i]; } // sum of stored intervals
        mean = sum / ivCount;           // their average
        diff = (n > mean) ? (n - mean) : (mean - n); // distance from the average
        if (diff * 10 > mean * 3)       // more than 30 % away -> missed or double beat
        {
            if (++badCnt >= 3) { ivCount = 0; ivPos = 0; badCnt = 0; } // re-sync after 3 misfits
            return;                         // leave early: nothing more to do
        }
    }
    badCnt = 0;                         // good interval
    iv[ivPos] = n;                      // store it
    ivPos = (u8)((ivPos + 1) % 4);      // circular
    if (ivCount < 4) { ivCount++; }     // fill level
}

static void Compute_Spo2(void)              // calculate SpO2 from the finished 2 s window
{
    float rmsIr, rmsRed, dcIr, dcRed, R, s; // window statistics
    rmsIr  = (float)sqrt(sumIr2  / winN);   // AC (rms) of IR
    rmsRed = (float)sqrt(sumRed2 / winN);   // AC (rms) of RED
    dcIr   = sumDcIr  / winN;           // DC of IR
    dcRed  = sumDcRed / winN;           // DC of RED
    spo2Ok = 0;                         // assume invalid
    if (rmsIr < 20.0f || rmsRed < 5.0f || dcIr < 1.0f || dcRed < 1.0f) { return; } // too weak / noisy
    R = (rmsRed / dcRed) / (rmsIr / dcIr); // ratio of ratios
    if (R < 0.2f || R > 2.0f) { return; }  // physically unrealistic
    s = ALGO_SPO2_A * R * R + ALGO_SPO2_B * R + ALGO_SPO2_C; // calibration curve
    if (s > 100.0f) { s = 100.0f; }     // cannot exceed 100 %
    if (s < ALGO_SPO2_VALID_MIN) { return; } // unrealistic -> invalid
    spo2Val = (u32)(s + 0.5f);          // round to integer percent
    spo2Ok = 1;                         // valid
}

void Algo_ProcessSample(u32 red, u32 ir)    // feed one RED+IR sample into the algorithm
{
    float acIr, acRed, fIr, fRed, a, alpha; // raw AC and smoothed AC per channel, |fIr|, DC tracker coefficient
    u32 pk, minGap, sumIv = 0; u8 j;    // beat index, refractory length, interval sum, loop counter

    if (ir < PW_FINGER_IR_MIN)          // weak IR -> no finger
    {
        if (noFingerCnt < 10) { noFingerCnt++; } // debounce: need 10 weak samples in a row
        if (noFingerCnt >= 10 && finger) { Algo_Reset(); noFingerCnt = 10; } // finger really gone
        return;                             // leave early: nothing more to do
    }
    noFingerCnt = 0;                    // strong IR again
    if (!finger)                        // finger just placed
    {
        finger = 1; settle = 0; holdoff = 0; // start settling
        Soft_Clear();                   // clean detector
        memset(&chIr, 0, sizeof(chIr)); memset(&chRed, 0, sizeof(chRed)); // clean filters
        chIr.dc = (float)ir; chRed.dc = (float)red; // start DC at the first sample (no big transient)
    }
    idx++;                              // advance the sample clock
    settle++;                           // time since placement
    alpha = (settle < ALGO_FAST_SAMPLES) ? ALGO_DC_ALPHA_FAST : ALGO_DC_ALPHA; // fast DC while the finger settles
    fIr  = Chan_Step(&chIr,  (float)ir,  alpha, &acIr);  // filter IR
    fRed = Chan_Step(&chRed, (float)red, alpha, &acRed); // filter RED

    if (fabs(acIr) > ALGO_MOTION_FRAC * chIr.dc)  // sudden large swing = motion (TC05)
    {
        Soft_Clear();                   // throw away beats and window
        holdoff = ALGO_HOLDOFF;         // wait for the signal to calm down
        return;                             // leave early: nothing more to do
    }
    if (holdoff) { holdoff--; return; }  // still holding off

    a = (float)fabs(fIr);               // magnitude of the smoothed IR AC signal
    if (a > amp) { amp = a; } else { amp *= ALGO_AMP_DECAY; } // running amplitude
    if (amp > ALGO_MIN_AC && fIr < -0.3f * amp) { armed = 1; } // signal swung clearly negative: arm detector
    if (armed && fIr >= 0.0f)           // rising through zero = one beat (one crossing per cycle, notch ignored)
    {
        armed = 0;                      // wait for the next negative swing
        pk = idx;                       // beat time in samples
        minGap = ALGO_MIN_GAP;          // default refractory period (300 ms)
        if (ivCount >= 2)               // once the rhythm is known ...
        {
            for (j = 0; j < ivCount; j++) { sumIv += iv[j]; } // ... use 70 % of the average interval
            if ((sumIv / ivCount) * 7 / 10 > minGap) { minGap = (sumIv / ivCount) * 7 / 10; }  // refractory time = 70 % of the average interval, if longer
        }
        if (!havePeak) { havePeak = 1; lastPeak = pk; } // first beat: just remember it
        else if ((pk - lastPeak) >= minGap)             // ignore double triggers
        {
            Add_Interval(pk - lastPeak);// measure the beat interval
            lastPeak = pk;                  // this beat becomes the new reference
        }
    }

    sumIr2 += fIr * fIr; sumRed2 += fRed * fRed;  // accumulate AC energy
    sumDcIr += chIr.dc; sumDcRed += chRed.dc;     // accumulate DC
    if (++winN >= ALGO_WIN)             // window complete (2 s)
    {
        Compute_Spo2();                 // new SpO2 value
        sumIr2 = sumRed2 = sumDcIr = sumDcRed = 0.0f; winN = 0; // next window
    }
}

void Algo_GetResult(AlgoResult *r)          // read the latest heart rate / SpO2 result
{
    u32 sum = 0, bpm = 0; u8 i, bpmOk = 0; // interval sum, result, validity
    r->finger = finger; r->valid = 0; r->motion = (u8)(holdoff > 0); // basic flags
    r->bpm = 0; r->spo2 = 0; r->progress = 0;   // default outputs
    if (!finger) { return; }            // nothing more to say
    r->progress = (u8)((settle >= ALGO_SETTLE_SAMPLES) ? 99 : (settle * 99UL / ALGO_SETTLE_SAMPLES)); // time-based progress, 99 until valid
    if (ivCount >= 2)                   // need at least 2 intervals (3 beats)
    {
        for (i = 0; i < ivCount; i++) { sum += iv[i]; } // total samples of N beats
        bpm = (60UL * PW_SAMPLE_RATE_HZ * ivCount + sum / 2) / sum; // BPM = 60*fs*N / sum, rounded
        bpmOk = (u8)(bpm >= ALGO_HR_VALID_MIN && bpm <= ALGO_HR_VALID_MAX  // BPM must be realistic ...
                     && (idx - lastPeak) <= (4UL * PW_SAMPLE_RATE_HZ)); // and a beat in the last 4 s
    }
    r->bpm = bpm; r->spo2 = spo2Val;    // report numbers
    r->valid = (u8)(bpmOk && spo2Ok && holdoff == 0 && settle >= ALGO_SETTLE_SAMPLES); // all checks pass
    if (r->valid) { r->progress = 100; }    // done
}
