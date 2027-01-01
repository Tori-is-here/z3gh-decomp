/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libgraph_00100CF8.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct {
    unsigned long SCAX0 : 11;
    unsigned long pad11 : 5;
    unsigned long SCAX1 : 11;
    unsigned long pad27 : 5;
    unsigned long SCAY0 : 11;
    unsigned long pad43 : 5;
    unsigned long SCAY1 : 11;
    unsigned long pad59 : 5;
} Scissor_r3;
typedef struct {
    u8 pad[0x20];
    unsigned long xyoffset;
    u8 pad2[8];
    Scissor_r3 scissor;
} DrawEnv_r3;
void sceGsSetHalfOffset_00101230(DrawEnv_r3 *draw, short cx, short cy, short half)
{
    long y = ((long)cy - (long)((draw->scissor.SCAY1 + 1) >> 1)) << 4;
    long x = ((long)cx - (long)((draw->scissor.SCAX1 + 1) >> 1)) << 4;

    if (half) {
        draw->xyoffset = (unsigned long)x | ((unsigned long)(y + 8) << 32);
    } else {
        draw->xyoffset = (unsigned long)x | ((unsigned long)y << 32);
    }
}
