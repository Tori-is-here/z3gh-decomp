/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/dtr.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

void func_00166BD0(u8 *arg0)
{
    *(s32 *)((u8 *)arg0 + 0x3C) = 0;
    *(s8 *)((u8 *)arg0 + 1) = 1;
}
extern void (*dtx_urpc_fn[64])(int object, int *data, unsigned int D_00412850);
