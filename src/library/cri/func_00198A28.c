/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_00191D58(s32, s32, s32);
typedef struct {
    u8 pad[0x70];
    s32 f70;
} SfdT_x00194320;
s32 *func_00198AF8(s32);
s32 func_00198DE0(s32, s32);
void func_00199020(s32);
s32 func_00198A28(s32 a0, s32 a1)
{
    SfdT_x00194320 *t = *(SfdT_x00194320 **)(a0 + 0x1C70);
    s32 *e;
    s32 r, v;

    e = func_00198AF8(a0);
    if (*e != 1) {
        return ((s32(*)(s32, s32))func_00191D58)(a0, 0xFF000F0E);
    }
    r = func_00198DE0(a0, a1);
    v = t->f70;
    if (v != r) {
        return ((s32(*)(s32, s32))func_00191D58)(a0, 0xFF000F0F);
    }
    *e = 0;
    func_00199020(v);
    return 0;
}
