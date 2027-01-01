/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/dtr.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

extern void (*dtx_urpc_fn[64])(int object, int *data, unsigned int D_00412850);
void func_00166F38(u8 *arg0)
{
    u8 *new_var;
    int new_var2;
    *((s32 *)(((u8 *)arg0) + 0x2C)) = 0;
    do {
        *((s32 *)(((u8 *)arg0) + 0x20)) = (new_var2 = 0);
        *((s32 *)(((u8 *)arg0) + 0x24)) = 0;
    } while (0);
    new_var = arg0;
    *((s32 *)(((u8 *)new_var) + 0x28)) = 0;
}
