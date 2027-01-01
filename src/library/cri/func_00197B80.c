/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct {
    s32 w[11];
} Sfd2C_x00193478;
s32 func_00199EC0(s32);
s32 func_0019A7E8(s32);
void func_00197C28(s32, s32);
void func_00197B80(s32 a0, s32 a1)
{
    *(Sfd2C_x00193478 *)(a1 + 0xC) = *(Sfd2C_x00193478 *)(a0 + 0xD80);
    if (func_00199EC0(a0) != 0) {
        *(s32 *)(a1 + 0xD8) = func_0019A7E8(a0);
    }
    func_00197C28(a0, a1);
}
