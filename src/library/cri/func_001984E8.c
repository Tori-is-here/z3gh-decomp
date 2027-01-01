/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct {
    s32 a;
    s32 b;
    s32 c;
    u8 tm[0x2C];
    s32 f38;
    s32 f3C;
    s32 f40;
    s32 f44;
    s32 f48;
    s32 f4C;
    s32 f50;
    s32 pad54;
    u8 q[0x80];
    s32 fD8;
} SfdEnt_x00193DE0;
void func_0019E718(void *, s32);
void func_00198588(void *);
void func_001984E8(SfdEnt_x00193DE0 *e, s32 *src, s32 n)
{
    s32 i;

    for (i = 0; i < n; i++, e++) {
        e->a = 0;
        e->b = 0;
        func_0019E718(e->tm, 0);
        e->c = src[i];
        e->f38 = 0;
        e->f3C = 1;
        e->f40 = 0;
        e->f44 = 0;
        e->f48 = 0;
        e->f4C = 0;
        e->f50 = 0;
        func_00198588(e->q);
        e->fD8 = 0;
    }
}
