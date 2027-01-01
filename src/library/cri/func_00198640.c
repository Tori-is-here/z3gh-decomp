/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct {
    s32 w[9];
} W9;
typedef struct {
    s32 w[2];
} W2;
typedef struct {
    s32 w[16];
} W16;
extern W9 D_0044A988;
extern W2 D_0044A9B0;
extern W16 D_0044A9B8;
void func_0019A380(void *);
s32 func_001987B0(s32);
s32 func_00191D58(void *, s32);
s32 func_00198640(u8 *a0)
{
    s32 *s;
    s32 h;

    s = *(s32 **)(a0 + 0x1C70);
    h = s[0];
    if (h == 0) {
        return 0;
    }
    D_0044A988 = *(W9 *)(s + 1);
    D_0044A9B0 = *(W2 *)(s + 10);
    D_0044A9B8 = *(W16 *)(s + 12);
    func_0019A380(a0);
    if (func_001987B0(h)) {
        return func_00191D58(a0, 0xFF000F0C);
    }
    s[0] = 0;
    return 0;
}
