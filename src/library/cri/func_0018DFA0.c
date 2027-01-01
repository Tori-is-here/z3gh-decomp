/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct SfdAdxCtx_9898 {
    void *adxt;
    unsigned char pad[0x30 - 4];
    int carry;
} SfdAdxCtx_9898;
typedef struct SfdRatio_9898 {
    long num;
    long den;
} SfdRatio_9898;
typedef struct SfdPly_9898 {
    unsigned char pad0[0xFA0];
    void *tst;
    unsigned char pad1[0x1CB4 - 0xFA4];
    SfdAdxCtx_9898 *ctx;
} SfdPly_9898;
void func_0018E0E0(SfdPly_9898 *h, int mode);
int func_0018D880(void *adxt);
int ADXT_GetSfreq(void *adxt);
void func_0018E168(SfdPly_9898 *h, int *pos, int size);
int func_00160EE0(void *adxt, int at);
void func_001A0A58(void *tst, SfdRatio_9898 *pair);
int func_0018DFA0(SfdPly_9898 *h, unsigned int mode)
{
    SfdAdxCtx_9898 *ctx;
    void *adxt;
    int size;
    int pos;
    int at;
    int carry;
    SfdRatio_9898 pair;

    ctx = h->ctx;
    adxt = ctx->adxt;
    switch (mode) {
    case 0:
        ctx->carry = 0;
        func_0018E0E0(h, 0);
        break;
    case 1:
        func_0018E0E0(h, 1);
        break;
    case 2:
        if (func_0018D880(adxt) == 0) {
            break;
        }
        size = ADXT_GetSfreq(adxt);
        func_0018E168(h, &pos, size);
        at = pos + ctx->carry;
        carry = at - func_00160EE0(adxt, at);
        pair.num = pos;
        pair.den = size;
        ctx->carry = carry;
        func_001A0A58(&h->tst, &pair);
        break;
    }
    return 0;
}
