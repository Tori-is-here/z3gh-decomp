/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/ps2rna.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

extern s32 D_003D08D8;
extern s32 D_003D08D0;
extern s32 D_003D0904;
extern s32 D_003D0908;
s32 func_00167438(s32, s32, s32, s32, s32);
void func_0016DC08(void)
{
    if (D_003D08D8 == 1 && D_003D08D0 <= 0) {
        return;
    }
    func_00167438(0xC, 0, 0, 0, 0);
    D_003D0904 = 0;
    D_003D0908 = 0;
}
