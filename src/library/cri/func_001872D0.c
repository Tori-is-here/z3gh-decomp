/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/adx_001563B0.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_001872F8();
s32 func_00187310();
s32 run_adxps2_worker_iteration();
void func_001872D0(void)
{
    func_001872F8();
    run_adxps2_worker_iteration();
    func_00187310();
}
