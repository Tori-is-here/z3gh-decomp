/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_00198C68(u8 *p)
{
    s32 v = *(s32 *)(p + 0x31E8);
    u8 *q = *(u8 **)(p + 0x1C70);
    if (v == 0) {
        return 0;
    }
    if (*(s32 *)(q + 0x88) > 0) {
        return 0;
    }
    return v + 0xAC4;
}
