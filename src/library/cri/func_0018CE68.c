/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct {
    unsigned char p[0x38];
    int pos;
    void *step;
} Ctx_88760;
typedef struct {
    unsigned char p0[0xCC0];
    unsigned char tim[0x1CB4 - 0xCC0];
    Ctx_88760 *ctx3;
} Ply_88760;
int func_0018D450(void *h, int *nch, int *rate);
int func_0019EB90(void *ring, int rate);
int func_0019E0E8(void *h, int id);
void func_0019EC58(void *ring, int v, int rate);
int func_0019EBE0(void *ring, int rate, int *atEnd);
int func_0018D0C8(char *buf, int n, int *found);
int func_00161118(char *buf, int size, int *footer);
void func_0019DF20(void *h, int id, int value);
int func_0018D150(void *h, int nch, int back);
void func_0018CDB0(void);
void func_0018CE68(Ply_88760 *h, char *buf, int size, int *used)
{
    void *ring = h->tim;
    Ctx_88760 *ctx;
    int nch;
    int rate;
    int atEnd;
    int found;
    int footer;
    int lo;
    int hi;
    int diff;
    int result;
    int total;
    int chunk;
    int back;
    int r;
    *used = 0;
    ctx = h->ctx3;
    if (func_0018D450(h, &nch, &rate) != 0) {
        ctx->step = (void *)func_0018CDB0;
        return;
    }
    lo = func_0019EB90(ring, rate);
    if (lo < 0)
        return;
    if (func_0019E0E8(h, 5) == 0) {
        func_0019EC58(ring, lo, rate);
        ctx->step = (void *)func_0018CDB0;
        return;
    }
    hi = func_0019EBE0(ring, rate, &atEnd);
    if (hi < 0)
        return;
    result = 0;
    func_0019EC58(ring, hi, rate);
    diff = hi - lo - ctx->pos;
    if (diff >= 0) {
        total = (diff >> 5) * nch * 18;
        found = 0;
        if (total > 0) {
            chunk = size / (nch * 18) * nch * 18;
            chunk = chunk < total ? chunk : total;
            result = func_0018D0C8(buf, chunk, &found);
            ctx->pos += result / (nch * 18) << 5;
            total -= chunk;
        }
        if (total <= 0 && atEnd != 0) {
            ctx->step = (void *)func_0018CDB0;
            found = func_00161118(buf, size, &footer);
        }
        if (found != 0)
            func_0019DF20(h, 6, 0);
    } else if (atEnd != 0) {
        back = -diff;
        back = back / 32 * 32;
        if (back > 0) {
            r = func_0018D150(h, nch, back);
            ctx->pos -= r;
            back -= r;
        }
        if (back <= 0)
            ctx->step = (void *)func_0018CDB0;
    }
    *used = result;
}
