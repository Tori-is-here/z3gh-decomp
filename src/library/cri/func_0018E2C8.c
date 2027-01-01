/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_0018E2C8(u8 *p)
{
    s32 v = *(s32 *)(p + 0x31E8);
    u8 *q = *(u8 **)(p + 0x1CB4);
    if (v == 0) {
        return 0;
    }
    if (*(s32 *)(q + 0x40) > 0) {
        return 0;
    }
    return v + 0xD00;
}
