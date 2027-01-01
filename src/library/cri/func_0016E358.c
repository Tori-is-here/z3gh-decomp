/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/ps2rna.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_0016E3B8();
s32 func_0016E450();
extern s32 D_003D08D0;
extern s32 D_003D08D8;
void func_0016E358(s32 arg0)
{
    if (D_003D08D8 != 1) {
        goto block_4;
    }
    if (D_003D08D0 > 0) {
        goto block_3;
    }
    return;
block_3:
block_4:
    func_0016E3B8(arg0, 0);
    func_0016E450(arg0, 0);
    return;
}
