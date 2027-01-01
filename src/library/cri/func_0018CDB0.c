/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct {
    u8 *p;
    s32 n;
    s32 pad[2];
} SjChunk;
void func_0018CCF8(s32, s32, SjChunk *);
void func_0017C8F8(void *, void *, s32);
void func_0018CD28(s32, s32, SjChunk *);
void func_0018CDB0(u8 *a0, void *a1, s32 a2, s32 *a3)
{
    u8 *s1;
    s32 sj;
    SjChunk ck;
    s32 n;

    s1 = *(u8 **)(a0 + 0x1CB4);
    sj = *(s32 *)(s1 + 4);
    func_0018CCF8(sj, *(s32 *)(s1 + 8), &ck);
    n = ck.n;
    if (a2 < n)
        n = a2;
    if (0x19000 < n)
        n = 0x19000;
    func_0017C8F8(ck.p, a1, n);
    func_0018CD28(sj, n, &ck);
    *(s32 *)(s1 + 0x48) += n;
    *a3 = n;
}
