/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libgraph_00100CF8.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 AddIntcHandler(s32, s32, s32);
s32 RemoveIntcHandler(s32, s32);
s32 func_0010AD40(s32);
s32 func_0010ADA8(s32);
void *sceGsGetGParam();
s32 func_00101190(s32 arg0)
{
    s32 temp_s2;
    u8 *temp_s0;
    s32 new_var;
    temp_s0 = sceGsGetGParam();
    temp_s2 = *((s32 *)(((u8 *)temp_s0) + 8));
    if ((new_var = arg0) == 0) {
        func_0010AD40(2);
        RemoveIntcHandler(2, *((s32 *)(((u8 *)temp_s0) + 0xC)));
        *((s32 *)(((u8 *)temp_s0) + 8)) = (*((s32 *)(((u8 *)temp_s0) + 0xC)) = 0);
    } else {
        if (temp_s2 != 0) {
            func_0010AD40(2);
            RemoveIntcHandler(2, *((s32 *)(((u8 *)temp_s0) + 0xC)));
        }
        *((s32 *)(((u8 *)temp_s0) + 8)) = new_var;
        *((s32 *)(((u8 *)temp_s0) + 0xC)) = AddIntcHandler(2, arg0, -1);
        func_0010ADA8(2);
    }
    return temp_s2;
}
