/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libmpeg/kfiv_mpeg.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* Taken from https://github.com/Voicedrew11/kfiv-decomp (src/sce/libmpeg/mpeg.c, MIT); compiled with ee-gcc 2.9-991111-01 -O2 -G0. */
#include "common.h"

s32 func_00103238(s32 *);
s32 func_00109738(s32 *, s32 *);
extern s32 D_00414898;
extern s32 D_004148B8;
s32 func_00108068(s32 *arg0)
{
    s32 temp_v0;
    u8 *var_s1;

    if ((*(s32 *)((u8 *)arg0 + 0x184) == 3) && (*(s32 *)((u8 *)arg0 + 0x130) != 0)) {
        func_00109738(arg0, &D_00414898);
        *(s32 *)((u8 *)arg0 + 0x130) = 0;
    }
    switch (*(s32 *)((u8 *)arg0 + 0x184)) { /* irregular */
    case 3:
        var_s1 = *(u8 **)((u8 *)arg0 + 0x1D0);
        break;
    case 1:
        var_s1 = *(u8 **)((u8 *)arg0 + 0x1E0);
        break;
    case 2:
        var_s1 = *(u8 **)((u8 *)arg0 + 0x1F0);
        break;
    default:
        var_s1 = *(u8 **)((u8 *)arg0 + 0x1D0);
        func_00109738(arg0, &D_004148B8);
        break;
    }
    temp_v0 = func_00103238(arg0);
    if (temp_v0 != 0) {
        *(s32 *)((u8 *)var_s1 + 0x28) = 1;
    }
    return temp_v0;
}
