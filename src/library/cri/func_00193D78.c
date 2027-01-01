/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_00193DC8(u8 *);
s32 func_00193D78(u8 *p)
{
    if (*(s32 *)(p + 0x31E8) == 0) {
        return 0;
    }
    if (func_00193DC8(p) > 0) {
        return 0;
    }
    return *(s32 *)(p + 0x31E8) + 0x8A0;
}
