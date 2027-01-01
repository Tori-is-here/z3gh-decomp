/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 memcpy(s32, s32, s32);
typedef struct {
    s32 *dst;
    s32 n;
} SfdBuf_x00193608;
typedef struct {
    u8 pad[0x54];
    SfdBuf_x00193608 *buf;
    u8 pad2[0x18];
    s32 f70;
} SfdEnt_x00193608;
void func_00197F30(void *, void *);
void func_00197DB8(s32, s32 *, s32 *, s32 *);
void func_00197D10(s32 a0, SfdEnt_x00193608 *a1, s32 a2)
{
    u8 *t = *(u8 **)(a0 + 0x1C70);
    s32 ty, p, n;

    if ((u32)(a1->f70 - 1) < 2) {
        func_00197F30(t + 0xF40, a1->buf);
    }
    func_00197DB8(a2, &ty, &p, &n);
    if (ty == 3) {
        memcpy(a1->buf->dst, p, n);
        a1->buf->n = n;
    } else {
        func_00197F30(a1->buf, t + 0xF40);
    }
}
