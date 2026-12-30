/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/unk/unk_old_0020A4D0.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt).
 * Changes: headers inlined, symbols renamed to this project's names. */
#ifndef COMMON_H
#define COMMON_H
#ifndef TYPES_H
#define TYPES_H
typedef signed char s8;
typedef signed int s32;
typedef unsigned int u32;
#ifndef NULL
#define NULL ((void *)0)
#endif
#endif
#endif
#ifndef S128_DEFINED
#define S128_DEFINED
#endif
s32 advance_pseudorandom_state(s32);
extern s8 D_004219D0[];
s32 func_0021AB30(s32 x) {
    s32 r;
    s32 n;
    s8 *s0;
    s8 *p;

    x = (x > 11) ? 11 : ((x < 0) ? 0 : x);
    n = 0;
    s0 = D_004219D0 + x * 2;
    p = s0;
    while (n < 4 && *p >= 0) {
        p++;
        n++;
    }
    if (n <= 0) {
        r = -1;
    } else if (n == 1) {
        r = *s0;
    } else {
        r = s0[(u32)advance_pseudorandom_state(0x20) % (u32)n];
    }
    return r;
}
