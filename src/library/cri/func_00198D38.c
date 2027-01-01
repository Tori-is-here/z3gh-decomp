/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_00191D58(s32, s32, s32);
s32 func_00191F78();
typedef struct {
    s32 a;
    s32 n;
} SfdEnt_x00194630;
SfdEnt_x00194630 *func_00198DE0(s32, s32);
void func_00198D38(s32 a0, s32 a1)
{
    SfdEnt_x00194630 *e;
    s32 v;

    if (func_00191F78(a0) != 0) {
        ((s32(*)(s32, s32))func_00191D58)(0, 0xFF000189);
        return;
    }
    e = func_00198DE0(a0, a1);
    if (e == 0) {
        ((s32(*)(s32, s32))func_00191D58)(a0, 0xFF000F31);
    } else {
        v = e->n - 1;
        if (v < 0) {
            v = 0;
        }
        e->n = v;
    }
    *(s32 *)(a0 + 0x978) -= 1;
}
