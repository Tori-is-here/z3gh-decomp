/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sj.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 memset(s32 *, s32, s32);
void func_0016EF58(void);
void func_0016EF70(void);
void func_0016F690(u8 *arg0)
{
    func_0016EF58();
    if (arg0 != NULL) {
        memset(arg0, 0, 0x40);
        *(s32 *)((u8 *)arg0 + 4) = 0;
    }
    func_0016EF70();
}
