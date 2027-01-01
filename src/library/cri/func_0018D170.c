/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct SfdAdxCtx_A68 {
    unsigned char pad0[0x3C];
    void (*step)(void);
} SfdAdxCtx_A68;
typedef struct SfdPly_A68 {
    unsigned char pad0[0x1CB4];
    SfdAdxCtx_A68 *ctx;
} SfdPly_A68;
int func_00161080(unsigned char *buf, int size, int *len);
int func_00191AC8(SfdPly_A68 *h);
unsigned char *func_0018D228(SfdPly_A68 *h, unsigned char *buf, int size);
void func_0018CE68(void);
void func_0018D170(SfdPly_A68 *h, unsigned char *buf, int size, int *used)
{
    SfdAdxCtx_A68 *ctx;
    int len;
    int n;

    *used = 0;
    ctx = (SfdAdxCtx_A68 *)*(int *)((unsigned char *)h + 0x1CB4);
    if (size < 288) {
        return;
    }
    if (func_00161080(buf, size, &len) != 0) {
        n = len;
    } else if (func_00191AC8(h) < 108) {
        n = func_0018D228(h, buf, size) - buf;
    } else {
        n = 0;
    }
    ctx->step = func_0018CE68;
    *used = n;
}
