/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_00191D58(u8 *, s32);
void func_001984E8(u8 *, s32 *, s32);
s32 func_00196C48(u8 *ply, s32 *dim)
{
    u8 *b;
    s32 *c;
    s32 w, h, mode, n, i;
    u32 sz, t;
    s32 bw, bh;
    s32 cw, ch;
    s32 addr;

    b = *(u8 **)(ply + 0x1C70);
    c = (s32 *)(b + 4);
    w = dim[0];
    h = dim[1];
    mode = *(s32 *)(ply + 0x38);
    n = c[7];
    if (c[2] * c[3] < w * h) {
        return func_00191D58(ply, 0xFF000F17);
    }
    bw = w / 16;
    bh = h / 16;
    sz = (mode == 2) ? bw * bh * 1024 + 64 : bw * bh * 384 + 64;
    cw = c[5] / 16;
    ch = c[6] / 16;
    if (((mode == 2) ? cw * ch * 1024 + 64 : cw * ch * 384 + 64) < sz) {
        return func_00191D58(ply, 0xFF000F18);
    }
    addr = c[8];
    if (addr) {
        for (i = 0; i < n; i++) {
            ((s32 *)(b + 0x30))[i] = addr + i * sz;
        }
    } else {
        for (i = 0; i < n; i++) {
        }
    }
    *(s32 *)(b + 0x168) = n;
    func_001984E8(b + 0x16C, (s32 *)(b + 0x30), n);
    return 0;
}
