/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/adx_001619A0.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct {
    u8 pad_0[0xC];
    u32 unk_C;
} A_func_00161AF0;
s32 func_00162F70(A_func_00161AF0 *arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4)
{
    u32 v0;
    v0 = (u32)arg0;
    if ((s32)arg0->unk_C == 0) {
        *(u32 *)((u8 *)v0 + 20) = 1;
        *(u32 *)((u8 *)v0 + 24) = arg1;
        *(u32 *)((u8 *)v0 + 28) = arg2;
        *(u32 *)((u8 *)v0 + 32) = arg3;
        *(u32 *)((u8 *)v0 + 36) = arg4;
        v0 = 1;
        return v0;
    }
    v0 = 0;
    return v0;
}
