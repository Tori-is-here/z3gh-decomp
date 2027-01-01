/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_00191D58(s32, s32);
s32 func_00191F78();
s32 func_0019E0E8(void *, s32);
void func_0018E2F8(u8 *arg0, s32 arg1, s32 arg2)
{
    s32 p;
    s32 fn;

    if (func_00191F78(arg0) != 0) {
        func_00191D58(0, 0xFF0001A1);
        return;
    }
    if (func_0019E0E8(arg0, 6) != 0) {
        p = *(s32 *)(arg0 + 0x1DC4);
        fn = *(s32 *)(p + 4);
        ((void (*)(u8 *, s32, s32))fn)(arg0, arg1, arg2);
    }
}
