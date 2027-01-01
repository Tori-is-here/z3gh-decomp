/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

extern u8 D_0041E900[];
s32 func_00191AC8(void *);
void func_0018D170();
s32 func_0018D450(void *, s32 *, s32 *);
int memcmp(const void *, const void *, unsigned int);
void func_0018D348(u8 *a0, u8 *buf, s32 len, s32 *out)
{
    u8 *w;
    s32 i;
    s32 v[2];

    w = *(u8 **)(a0 + 0x1CB4);
    *out = 0;
    if (func_00191AC8(a0) >= 0x6C) {
        *(void **)(w + 0x3C) = func_0018D170;
        return;
    }
    for (i = 0; i < len - 0x12; i += 0x12) {
        if (memcmp(buf, D_0041E900, 0x12) != 0) {
            *(void **)(w + 0x3C) = func_0018D170;
            break;
        }
        buf += 0x12;
    }
    *out = i;
    if (func_0018D450(a0, &v[0], &v[1]) == 0) {
        *(s32 *)(w + 0x38) += (i / (v[0] * 18)) * 32;
    }
}
