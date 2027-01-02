/* ===== text_util.h : tiny text-building helpers (no sprintf) ===== */
#ifndef PW_TEXT_UTIL_H                      // header guard: stops this file being included twice
#define PW_TEXT_UTIL_H                      // header guard name
#include "types.h"                          // use: project integer types (u8, u16, u32, s32 ...)
/* Tiny string builders (no sprintf). Each returns the pointer to the terminating 0 so calls chain. */
char* Txt_Str(char *d, const char *s);          // append string
char* Txt_U32(char *d, u32 v);                  // append decimal number
char* Txt_U32Pad(char *d, u32 v, u8 width);     // append decimal, zero padded to width
char* Txt_Hex8(char *d, u8 v);                  // append two hex digits
u8    Txt_Equal(const char *a, const char *b);  // 1 if strings are equal
#endif                                      // end of header guard
