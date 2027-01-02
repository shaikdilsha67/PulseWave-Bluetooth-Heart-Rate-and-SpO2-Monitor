/* ===== hr_spo2_algo.h : heart rate and SpO2 calculation from raw RED/IR samples ===== */
#ifndef PW_HR_SPO2_ALGO_H                   // header guard: stops this file being included twice
#define PW_HR_SPO2_ALGO_H                   // header guard name
#include "types.h"                          // use: project integer types (u8, u16, u32, s32 ...)

typedef struct                              // result record of the algorithm
{
    u8  finger;                         // 1 = finger on sensor
    u8  valid;                          // 1 = bpm and spo2 below are trustworthy
    u8  motion;                         // 1 = heavy motion detected recently
    u8  progress;                       // 0..100 percent while measuring (100 = valid)
    u32 bpm;                            // heart rate, beats per minute
    u32 spo2;                           // oxygen saturation, percent
} AlgoResult;                               // end of the result record

void Algo_Reset(void);                          // forget everything (finger removed, menu closed)
void Algo_ProcessSample(u32 red, u32 ir);       // feed one sample at PW_SAMPLE_RATE_HZ
void Algo_GetResult(AlgoResult *r);             // latest result (call about once per second)
#endif                                      // end of header guard
