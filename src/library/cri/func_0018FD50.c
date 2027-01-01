/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct {
    s32 f0;
    s32 f4;
    u8 pad[0x44];
    s32 f4C;
    u8 pad2[0x24];
} SfdEnt74;
s32 func_001A07E0(u8 *, s32, s32, s32, s32);
s32 func_0018FD50(u8 *a0, s32 a1, s32 a2)
{
    SfdEnt74 *tbl = (SfdEnt74 *)(a0 + 0x1280);
    SfdEnt74 *e = &tbl[a1];
    if (e->f4 == 0) {
        return func_001A07E0(a0, e->f4C, 11, a2, 0);
    }
    return 0;
}
