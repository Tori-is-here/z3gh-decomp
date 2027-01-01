/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/adx_001563B0.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_001585D8();
extern volatile s32 D_003BC4FC;
void func_00159590(void)
{
    D_003BC4FC = 1;
    func_001585D8();
}
