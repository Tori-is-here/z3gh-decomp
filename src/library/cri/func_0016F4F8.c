/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sj.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_0016EF58();
s32 func_0016EF70();
s32 memset(s32 *, s32, s32);
extern s32 D_003D4160;
extern s32 D_003D4168;
void func_0016F4F8(void)
{
    s32 temp_v0;
    func_0016EF58();
    ;
    if ((temp_v0 = D_003D4160) == 0) {
        ;
        memset(&D_003D4168, 0, 0x4000);
    }
    D_003D4160 = D_003D4160 - (temp_v0 = -1);
    func_0016EF70();
}
