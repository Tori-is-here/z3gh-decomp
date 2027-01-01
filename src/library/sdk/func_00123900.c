/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libc.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

extern s32 __sclose;
extern s32 __sread;
extern s32 __sseek;
extern s32 __swrite;
void func_00123900(u8 *arg0, s16 arg1, s16 arg2, s32 arg3)
{
    *((s32 *)(((u8 *)arg0) + 0x54)) = arg3;
    *((s16 *)(((u8 *)arg0) + 0xC)) = arg1;
    *((s16 *)(((u8 *)arg0) + 0xE)) = arg2;
    *((s32 **)(((u8 *)arg0) + 0x20)) = &__sread;
    *((s32 **)(((u8 *)arg0) + 0x24)) = &__swrite;
    *((s32 **)(((u8 *)arg0) + 0x28)) = &__sseek;
    *((s32 **)(((u8 *)arg0) + 0x2C)) = &__sclose;
    do {
        *((s32 *)(((u8 *)arg0) + 0)) = 0;
        *((s32 *)(((u8 *)arg0) + 4)) = 0;
        *((s32 *)(((u8 *)arg0) + 8)) = 0;
        *((s32 *)(((u8 *)arg0) + 0x10)) = 0;
        *((s32 *)(((u8 *)arg0) + 0x14)) = 0;
        *((s32 *)(((u8 *)arg0) + 0x18)) = 0;
    } while (0);
    *((u8 **)(((u8 *)arg0) + 0x1C)) = arg0;
}
