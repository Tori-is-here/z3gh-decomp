/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sj.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

extern s32 D_003D4160;
extern s32 D_003D4168;
s32 memset(s32 *, s32, s32);
void func_0016EF58(void);
void func_0016EF70(void);
void func_0016F550(void)
{
    s32 temp_v0;

    func_0016EF58();
    temp_v0 = D_003D4160 - 1;
    D_003D4160 = temp_v0;
    if (temp_v0 == 0) {
        memset(&D_003D4168, 0, 0x4000);
    }
    func_0016EF70();
}
