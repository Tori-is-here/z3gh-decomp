/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/adx_001563B0.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

extern s32 D_00436970;
void func_00159A80(void)
{
    if (*(s32(**)(s32))((u8 *)(&D_00436970) + 0) != NULL) {
        (*(s32(**)(s32))((u8 *)(&D_00436970) + 0))(*(s32 *)((u8 *)(&D_00436970) + 4));
    }
}
