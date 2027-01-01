/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_00191D58(s32, s32, s32);
typedef struct {
    u8 pad[8];
    s32 (*fn)(s32, s32);
} SfdIf_x00189C80;
s32 func_00191F78();
s32 func_0019E0E8(s32, s32);
s32 func_0018E388(s32 a0, s32 a1)
{
    if (func_00191F78(a0, a1) != 0) {
        ((s32(*)(s32, s32))func_00191D58)(0, 0xFF0001A2);
        return 0;
    }
    if (func_0019E0E8(a0, 6) == 0) {
        return 0;
    }
    return (*(SfdIf_x00189C80 **)(a0 + 0x1DC4))->fn(a0, a1);
}
