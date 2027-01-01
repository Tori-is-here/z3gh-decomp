/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

void func_00192010(void *);
void func_00192028(void *);
s32 func_00199310(u8 *, u8 *);
s32 func_0019E0E8(u8 *, s32);
s32 func_0019FB68(u8 *, s32, s32);
u8 *func_001991D8(u8 *ply)
{
    u8 buf[16];
    u8 *best;
    u8 *prev;
    s32 cnt;
    s32 n;
    u8 *s;
    s32 ok;
    s32 i;
    u8 *t;

    best = 0;
    prev = 0;
    cnt = 0;
    func_00192010(buf);
    t = *(u8 **)(ply + 0x1C70);
    n = *(s32 *)(t + 0x168);
    s = t + 0x16C;
    for (i = 0; i < n; i++, s += 0xDC) {
        if (*(s32 *)s == 2 || *(s32 *)s == 4) {
            cnt++;
            if (func_00199310(prev, s)) {
                best = prev;
                prev = s;
            } else if (func_00199310(best, s)) {
                best = s;
            }
        }
    }
    ok = 0;
    if (*(s32 *)(ply + 0x48) == 4 && cnt >= 2) {
        if (func_0019E0E8(ply, 15)) {
            ok = func_0019FB68(ply, *(s32 *)(best + 0x38), *(s32 *)(best + 0x3C)) != 0;
        } else {
            ok = 1;
        }
    }
    if (!ok)
        best = 0;
    func_00192028(buf);
    return best;
}
