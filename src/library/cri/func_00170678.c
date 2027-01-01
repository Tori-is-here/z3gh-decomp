/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sj.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 strncpy_00128990(s32, s32, s32);
s32 func_00170530(s32, s32);
s32 memset(s32 *, s32, s32);
void func_00170678(u8 *arg0, s32 arg1)
{
    memset(*(s32 *)((u8 *)arg0 + 0), 0, *(s32 *)((u8 *)arg0 + 4));
    strncpy_00128990(*(s32 *)((u8 *)arg0 + 0), arg1, 7);
    func_00170530(*(s32 *)((u8 *)arg0 + 4) - 0x10, *(s32 *)((u8 *)arg0 + 0) + 8);
}
