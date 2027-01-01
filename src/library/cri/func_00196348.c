/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

void func_00196440(s32, s32, s32, s32, void *);
void func_00196650(void *, void *);
void func_00196348(u8 *a0, unsigned int a1, s32 a2, s32 a3)
{
    s32 *s;
    s32 i;
    s32 x;
    u16 v;
    u16 *p;
    s32 *new_var;
    s = (s32 *)(a0 + 0xCC0);
    do {
        i = ((s32 *)a1)[5];
        x = ((s32 *)a1)[7];
        a1 = ((s32 *)a1)[4];
    } while (0);
    if ((a3 != 0) && (a2 >= 0)) {
        func_00196440(a2, a1, x, i, a0 + 0xCDC);
        return;
    }
    if (s[0x68 / 4] == 0) {
        if ((*((s32 *)(a0 + 0x31E8))) != 0) {
            return;
        }
        s[7] = a1;
        s[8] = 0;
        s[9] = 0;
        s[10] = 0;
        s[11] = 0;
        s[12] = 0;
        return;
    }
    if (a3 != 0) {
        func_00196650(s + 27, s + 7);
        v = *((u16 *)(((u8 *)s) + 0x3A));
        *((u16 *)(((u8 *)s) + 0x4A2)) = v;
        *((u16 *)(((u8 *)(s + i)) + 0x4A2)) = v;
    } else {
        new_var = s;
        s[7] = s[27];
        s[8] = s[28];
        s[9] = s[29];
        s[10] = new_var[30];
        s[11] = s[31];
        s[12] = s[32];
    }
}
