/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/adx_001563B0.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 ExitDeleteThread();
s32 func_001585D8();
s32 func_00171D28();
extern volatile s32 D_003BC4E4;
extern volatile s32 D_003BC4F8;
extern volatile s64 D_003BC528;
extern volatile s64 D_003BC5A8;
extern volatile s64 D_003BC5B0;
void func_00158460(void)
{
    s32 temp_v0;

    if (D_003BC5A8 == 0) {
        do {
            D_003BC528 += 1;
            D_003BC4F8 = 1;
            temp_v0 = func_00171D28();
            D_003BC4F8 = 0;
            if (D_003BC4E4 == 1) {
                D_003BC4E4 = 0;
                func_001585D8();
            }
            if (temp_v0 == 0) {
                func_001585D8();
            }
        } while (D_003BC5A8 == 0);
    }
    D_003BC5B0 = 1;
    ExitDeleteThread();
}
