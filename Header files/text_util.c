/* ===== text_util.c : tiny text-building helpers (no sprintf) ===== */
#include "text_util.h"                      // use: small text-building helpers

char* Txt_Str(char *d, const char *s)       // append text
{
    while (*s) { *d++ = *s++; }         // copy every character
    *d = 0;                             // terminate
    return d;                           // point at the terminator
}

char* Txt_U32(char *d, u32 v)               // append a decimal number
{
    char t[11]; u8 n = 0;               // temp digit buffer (u32 has max 10 digits)
    do { t[n++] = (char)('0' + (v % 10)); v /= 10; } while (v); // digits, least significant first
    while (n) { *d++ = t[--n]; }        // write them back in reading order
    *d = 0;                             // terminate
    return d;                               // pointer to the end of the text (lets calls chain)
}

char* Txt_U32Pad(char *d, u32 v, u8 width)  // append a zero-padded number
{
    char t[11]; u8 n = 0;               // temp digit buffer
    do { t[n++] = (char)('0' + (v % 10)); v /= 10; } while (v); // extract digits
    while (n < width && n < 10) { t[n++] = '0'; } // pad with leading zeros
    while (n) { *d++ = t[--n]; }        // write in reading order
    *d = 0;                             // terminate
    return d;                               // pointer to the end of the text (lets calls chain)
}

char* Txt_Hex8(char *d, u8 v)               // append a byte as two hex digits
{
    const char *h = "0123456789ABCDEF"; // hex digit table
    *d++ = h[(v >> 4) & 0x0F];          // high nibble
    *d++ = h[v & 0x0F];                 // low nibble
    *d = 0;                             // terminate
    return d;                               // pointer to the end of the text (lets calls chain)
}

u8 Txt_Equal(const char *a, const char *b)  // 1 if two texts are equal
{
    while (*a && (*a == *b)) { a++; b++; } // walk while equal
    return (u8)(*a == *b);              // equal only if both ended together
}
