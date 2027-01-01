/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct {
    u8 pad[0x158];
    s32 total;
    s32 idx;
    s32 hist[32];
} SfdHist_x0018B8F0;
void func_00192010(s32 *);
void func_00192028(s32 *);
void func_0018FFF8(s32 a0, s32 a1)
{
    SfdHist_x0018B8F0 *h = (SfdHist_x0018B8F0 *)(a0 + 0xCC0);
    s32 buf[4];
    s32 i;

    func_00192010(buf);
    i = h->idx;
    i++;
    h->total += a1;
    h->hist[i % 32] = h->total;
    h->idx = i;
    func_00192028(buf);
}
