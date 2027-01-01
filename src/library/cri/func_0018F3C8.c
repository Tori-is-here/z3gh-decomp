/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* sfbuf_ResetConti: from https://github.com/LucasPicoli/god-hand-decomp (src/cod/003272c0.c, MIT); ee-gcc 2.96 -O2 -G0 */
#include "common.h"

extern void func_0018F458(void *buf, int a1, void *out0, void *out1);
typedef struct {
    int start;
    int len;
} SfChunk;
typedef struct {
    int pos;
    int next;
} SfConti;
typedef struct {
    void *dummy0;
    void *buf;
    int pad[4];
    SfConti conti;
} SfBuf;
void func_0018F3C8(SfBuf *a0)
{
    SfConti *s0;
    SfChunk chunk1;
    SfChunk chunk2;
    unsigned int pos;
    s0 = &a0->conti;
    func_0018F458(a0->buf, 1, &chunk1, &chunk2);
    pos = (unsigned int)s0->pos;
    if ((unsigned int)pos < (unsigned int)chunk1.start) {
        goto check2;
    }
    if ((unsigned int)pos < (unsigned int)(chunk1.start + chunk1.len)) {
        return;
    }
check2:
    if ((unsigned int)pos < (unsigned int)chunk2.start) {
        s0->pos = 0;
        s0->next = 0;
        return;
    }
    if ((unsigned int)pos < (unsigned int)(chunk2.start + chunk2.len)) {
        return;
    }
    s0->pos = 0;
    s0->next = 0;
}
