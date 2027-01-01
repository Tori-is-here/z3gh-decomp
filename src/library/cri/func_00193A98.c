/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

void func_00193A98(s32 *a0)
{
    s32 i;
    s32 *p;
    a0[0] = 0;
    a0[1] = 0;
    a0[2] = 0;
    a0[3] = 0x7FFFFFFF;
    a0[4] = 0x7FFFFFFF;
    a0[5] = 0;
    a0[6] = 0x7FFFFFFF;
    a0[7] = 0x7FFFFFFF;
    a0[8] = -1;
    a0[9] = -1;
    a0[10] = -1;
    a0[11] = -1;
    a0[12] = 0;
    for (i = 0x43, p = &a0[0x140 / 4]; i >= 0; i--) {
        *p-- = 0;
    }
    a0[0x144 / 4] = 0;
    a0[0x148 / 4] = 0;
}
