/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct {
    s32 w[4];
} Blk16;
void func_0018F0B8(u8 *p, s32 i, s32 j, Blk16 *src)
{
    p += i * 0x74;
    p += 0x1290;
    p += j * 16;
    *(Blk16 *)p = *src;
}
