/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libkernl_00113B88.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

extern void *D_003A46E0;
u8 *func_00115198(u8 *arg0)
{
    u8 **temp_v0;
    u8 *temp_v1;
    temp_v0 = *((u8 ***)(((u8 *)arg0) + 4));
    temp_v1 = *((u8 **)(((u8 *)arg0) + 0));
    if (temp_v0 != ((void *)0)) {
        *temp_v0 = temp_v1;
        arg0++;
        arg0--;
    } else {
        D_003A46E0 = temp_v1;
    }
    if (temp_v1 != ((void *)0)) {
        *((u8 ***)(((u8 *)temp_v1) + 4)) = (u8 **)(*((u8 ***)(((u8 *)arg0) + 4)));
    }
    *((u8 ***)(((u8 *)arg0) + 4)) = (void *)0;
    return temp_v1;
}
