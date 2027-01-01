/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/ps2rna.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

extern s32 D_003D08D0;
extern s32 D_003D08D8;
void func_0016E958(u8 *arg0, unsigned int arg1)
{
    if ((D_003D08D8 != 1) || (D_003D08D0 > 0)) {
        if (1) {
            *((s8 *)(((u8 *)arg0) + 0x32)) = arg1;
        }
    }
}
