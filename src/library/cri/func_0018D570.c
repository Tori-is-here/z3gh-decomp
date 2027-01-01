/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

extern s32 D_00444FEC;
s32 ADXT_GetStat(s32);
s32 ADXT_GetErrCode(s32);
s32 func_0019E0E8(void *, s32);
s32 func_00191D58(void *, s32);
void func_001A0A50(void *, s32);
void func_0018D7A8(void *, s32);
s32 func_0018D778(void *);
void func_00160E80(s32);
void func_0018D570(u8 *a0, s32 a1)
{
    s32 *s;
    s32 h;
    s32 st;
    s32 e;
    u8 *p;

    p = a0 + 0xFA0;
    s = *(s32 **)(a0 + 0x1CB4);
    h = s[0];
    st = ADXT_GetStat(h);
    e = ADXT_GetErrCode(h);
    if (e != 0) {
        D_00444FEC = e;
    }
    if (func_0019E0E8(a0, 0x1A) == 0) {
        e = 0;
    }
    switch (e) {
    case -1:
        func_00191D58(a0, 0xFF000C08);
        break;
    case 0:
        break;
    case -2:
        func_00191D58(a0, 0xFF000C09);
        break;
    default:
        func_00191D58(a0, 0xFF000C07);
        break;
    }
    if (st == 4 || st == 5) {
        func_001A0A50(p, 0);
    }
    if (st == 5 || e != 0) {
        func_0018D7A8(a0, 1);
    }
    if (func_0018D778(a0) != 1) {
        return;
    }
    if (a1 != 0) {
        return;
    }
    func_00160E80(h);
    if (s[0x48 / 4] != 0) {
        return;
    }
    func_0018D7A8(a0, 1);
}
