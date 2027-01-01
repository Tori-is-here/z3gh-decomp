/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfx.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_001A4390(s32, s32, s32 *);
s32 func_001A54D0();
extern s32 D_0041F5C0;
void SFXZ_SetZclip(u8 *arg0, f32 fparg0, f32 fparg1)
{
    u8 *new_var;
    if (func_001A54D0() != 1) {
        func_001A4390(0, 0, &D_0041F5C0);
    }
    new_var = ((u8 *)arg0) + 0x3C;
    *((f32 *)new_var) = fparg0;
    *((f32 *)(((u8 *)arg0) + 0x40)) = fparg1;
}
