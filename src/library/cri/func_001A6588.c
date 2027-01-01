/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfx.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

extern long D_003DF320;
extern float D_003DF328;
extern float D_003DF32C;
extern float D_003DF330;
void func_001A6588(long a0)
{
    D_003DF320 = a0;
    D_003DF328 = 1.0f / a0;
    D_003DF32C = 1000.0f / a0;
    D_003DF330 = 1000000.0f / a0;
}
