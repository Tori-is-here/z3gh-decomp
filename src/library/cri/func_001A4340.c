/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfx.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_001A3830(s32);
s32 func_001A4B48(s32);
extern s32 D_003DEC20;
void func_001A4340(u8 *arg0)
{
    s32 temp_s0;

    if (arg0 != NULL) {
        temp_s0 = *(s32 *)((u8 *)arg0 + 0x30);
        *(s32 *)((u8 *)arg0 + 0) = 0;
        func_001A4B48(*(s32 *)((u8 *)arg0 + 0x24));
        func_001A3830(temp_s0);
        D_003DEC20 -= 1;
    }
}
