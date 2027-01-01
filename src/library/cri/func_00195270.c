/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_0019A9A8(u8 *);
s32 func_00195950(u8 *);
void func_00198E70(u8 *);
s32 func_00194F28(u8 *);
s32 func_0018F760(u8 *, void *, s32 *);
void func_00198E90(u8 *, s32);
void func_00195548(u8 *);
s32 func_0018FF48(u8 *);
s32 func_00195600(u8 *, s32);
s32 func_0018FFB0(u8 *);
void func_00195828(u8 *, s32);
s32 func_00195908(u8 *, s32, s32);
void func_001954F8(u8 *, s32 *);
s32 func_00195A08(u8 *, s32 *, s32, s32);
s32 func_00196E00(u8 *);
s32 func_00196E10(u8 *, s32 *);
s32 func_00197380(u8 *, s32);
s32 func_001974E8(u8 *, s32);
s32 func_00197F78(u8 *, s32, s32);
s32 func_00195270(u8 *ply, s32 n, s32 fl, s32 nowait, s32 *out)
{
    s32 ck[4];
    s32 pic;
    u8 *q;
    u8 *t;
    u8 *s;
    s32 r;
    void *k;

    q = ply + 0x94C;
    *out = 0;
    t = ply + 0x1C68;
    k = *(void **)(t + 0x10);
    s = (u8 *)*(s32 *)(t + 0x8);
    *(s32 *)(q + 0x24) = 0;
    if (func_0019A9A8(ply) == 0) {
        if (func_00195950(ply) == 1) {
            func_00198E70(ply);
            return 0;
        }
        *(s32 *)(q + 0x24) = 1;
        return func_00194F28(ply);
    }
    if (*(s32 *)(s + 0x78) != 0xCC) {
        fl &= 0xCC;
    }
    r = func_0018F760(ply, k, &pic);
    if (r != 0) {
        return 0;
    }
    if (fl & 0xC8) {
        func_00198E90(ply, 1);
    }
    if (fl == 0x80) {
        func_00195548(ply);
        if (func_0018FF48(ply)) {
            if (func_00195600(ply, pic) == 0) {
                *out = 1;
            }
            goto end;
        }
        if (func_0018FFB0(ply)) {
            func_00195828(ply, pic);
            goto ok;
        }
    }
    if (nowait == 0) {
        if (func_00195908(ply, n, fl)) {
            func_00198E70(ply);
            goto end;
        }
        if (n < 5) {
            *(s32 *)(q + 0x24) = 1;
            goto end;
        }
    }
    if (fl & 0x4C) {
        func_001954F8(ply, ck);
        r = func_00195A08(ply, ck, pic, (fl & *(s32 *)(s + 0x78)) != 0);
        if (r != 0) {
            return r;
        }
        if (fl & *(s32 *)(s + 0x78)) {
            *(s32 *)(s + 0x78) = 0xCC;
        }
    } else if (fl & 2) {
        if (func_00196E00(ply) == 0) {
            return 0;
        }
        func_001954F8(ply, ck);
        if (func_00196E10(ply, ck)) {
            r = func_00197380(ply, pic);
            if (r == 0) {
                *out = 1;
            }
            goto end;
        } else {
            r = func_001974E8(ply, pic);
            goto end;
        }
    } else {
        if (fl == 0x80) {
            goto end;
        }
        if (func_00197F78(ply, pic, 0xCC) <= 0) {
            goto end;
        }
    }
ok:
    *out = 1;
end:
    return r;
}
