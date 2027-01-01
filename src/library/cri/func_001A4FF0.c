/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfx.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct {
    u8 pad[0x3C];
    float x;
    float y;
    void (*fn)(float, float, s32, s32);
} Sfx_r3001A0330;
void func_001A4E48(Sfx_r3001A0330 *, s32, s32, s32);
void func_001A5078(Sfx_r3001A0330 *, s32, s32);
void func_001A4FF0(Sfx_r3001A0330 *a0, s32 a1, s32 a2, s32 a3)
{
    s32 b = a3 + 0x200;

    func_001A4E48(a0, a1, a2, b);
    if (a0->fn == 0) {
        func_001A5078(a0, b, a3);
        return;
    }
    a0->fn(a0->x, a0->y, b, a3);
}
