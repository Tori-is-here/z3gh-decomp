/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfx.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

void func_001A4730(u8 *arg0, s32 arg1)
{
    *((s32 *)(((u8 *)arg0) + 0)) =
        (s32)((*((s32 *)(((u8 *)arg0) + 0))) + (arg1 * (*((s32 *)(((u8 *)arg0) + 4)))));
    *((s32 *)(((u8 *)arg0) + 8)) = (s32)((*((s32 *)(((u8 *)arg0) + 8))) - arg1);
}
