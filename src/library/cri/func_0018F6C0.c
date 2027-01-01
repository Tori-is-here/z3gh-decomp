/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct SjObj_x0018AFB8 {
    struct {
        u8 pad[0x24];
        s32 (*fn)(struct SjObj_x0018AFB8 *, s32);
    } *vt;
} SjObj_x0018AFB8;
typedef struct {
    s32 pad0;
    SjObj_x0018AFB8 *sj;
    u8 pad[0x18];
    s32 a;
    s32 b;
} SfdEl_x0018AFB8;
void func_00192010(s32 *);
void func_00192028(s32 *);
s32 func_0018F6C0(s32 a0, s32 a1)
{
    SfdEl_x0018AFB8 *e = (SfdEl_x0018AFB8 *)(a0 + a1 * 0x74 + 0x1290);
    s32 buf[4];
    s32 r, b;

    func_00192010(buf);
    r = e->a;
    b = e->b;
    if (r == 0 && b != 0) {
        r = b + e->sj->vt->fn(e->sj, 1);
    }
    if (r < 0) {
        r = 0x7FFFFFFF;
    }
    func_00192028(buf);
    return r;
}
