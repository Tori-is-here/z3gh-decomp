/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct {
    s32 base;
    s32 size;
    s32 x;
    s32 bits;
    s32 n;
    s32 f14;
    s32 f18;
    s32 f1C;
} SfdEl_x0018A678;
void func_0018ED80(s32 a0, s32 a1, s32 bits, s32 n, s32 x)
{
    SfdEl_x0018A678 *e = (SfdEl_x0018A678 *)((a0 + (a1 * 0x74)) + 0x1290);
    s32 bytes;
    int new_var;
    s32 v = e->size;
    s32 new_var2;
    int new_var3;
    s32 new_var4;
    s32 base = e->base;
    if (n >= 2) {
        v = v / n;
    }
    bytes = (bits + 7) / 8;
    new_var4 = bytes;
    e->bits = bits;
    e->n = n;
    new_var3 = base + v;
    e->x = x;
    new_var = new_var3;
    new_var2 = base;
    e->f14 = new_var2;
    e->f18 = new_var;
    e->f1C = v / new_var4;
}
