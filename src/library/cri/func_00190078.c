/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct {
    u8 pad[0x1E0];
    s32 f1E0;
    s32 pad1E4;
    s32 wr;
    s32 rd;
    s32 ring[32];
} SfdCC0_x0018B970;
void func_00192010(s32 *);
void func_00192028(s32 *);
s32 func_00190078(s32 a0, s32 a1, s32 a2)
{
    SfdCC0_x0018B970 *h = (SfdCC0_x0018B970 *)(a0 + 0xCC0);
    s32 buf[4];
    s32 r;
    s32 i;

    func_00192010(buf);
    i = h->wr;
    r = 0;
    if (i - h->rd < 32) {
        h->f1E0 = a2;
        h->ring[i % 32] = a1;
        r = 1;
        h->wr++;
    }
    func_00192028(buf);
    return r;
}
