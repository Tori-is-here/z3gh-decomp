/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef s32 (*Fn_E0A0)(u8 *, s32, s32, s32, s32);
extern Fn_E0A0 D_0041EB70[];
s32 func_0017EB40(s32, s32 *);
s32 func_00191D58(u8 *, s32);
void func_001933D0(u8 *, s32);
s32 func_00192920(s32, s32, s32, s32, s32, s32);
s32 func_001927A8(u8 *ply, s32 x, s32 lim, s32 *outlen, s32 *outst)
{
    s32 ck[8];
    u8 *sj;
    s32 ret;
    s32 len;
    s32 st;
    s32 fn;
    s32 c0, c1, c2, c5;

    ret = 0;
    *outlen = 0;
    *outst = 0;
    sj = (u8 *)*(s32 *)(ply + 0x1C2C);
    if (func_0017EB40(*(s32 *)sj, ck)) {
        ret = func_00191D58(ply, 0xFF000D06);
    }
    len = ck[7];
    c0 = ck[0];
    c1 = ck[1];
    c2 = ck[2];
    c5 = ck[5];
    if (len < 0) {
        return func_00191D58(ply, 0xFF000D0E);
    }
    if (len == 0) {
        *outlen = 0;
        *outst = 1;
        return 0;
    }
    if (lim < len) {
        func_001933D0(ply, 0);
        return 0;
    }
    fn = *(s32 *)((s32)sj + c0 * 4 - 0x2BC);
    if (fn) {
        *outst = func_00192920(fn, *(s32 *)(sj + 0x144), *(s32 *)(sj + 0x148), c0, x, len);
    } else {
        *outst = D_0041EB70[c1](ply, c2, x, len, c5);
    }
    st = *outst;
    if (st != 0) {
        if (st == 1) {
            *outlen = len;
        } else {
            ret = st;
        }
    }
    return ret;
}
