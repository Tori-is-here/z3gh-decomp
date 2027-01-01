/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct {
    s32 kind;
    s32 f4;
    u8 pad[0x8];
    s32 s[0x19];
} SfdEnt74;
s32 func_00191D58(u8 *, s32);
void func_00192010(void *);
void func_00192028(void *);
s32 func_0018F9A0(u8 *a0, s32 idx, s32 n)
{
    SfdEnt74 *tbl = (SfdEnt74 *)(a0 + 0x1280);
    SfdEnt74 *e = &tbl[idx];
    s32 *s;
    s32 r = 0;
    s32 v;
    s32 lk[4];

    if (n == 0) {
        return 0;
    }
    if (e->f4 == 0) {
        return func_00191D58(a0, 0xFF000401);
    }
    s = e->s;
    func_00192010(lk);
    s[8] += n;
    if (s[8] >= s[7]) {
        s[8] -= s[7];
    }
    s[10] += n;
    if (s[10] > s[11] + s[7]) {
        r = func_00191D58(a0, 0xFF000406);
    }
    *(s32 *)(a0 + 0x44) = 1;
    func_00192028(lk);
    return r;
}
