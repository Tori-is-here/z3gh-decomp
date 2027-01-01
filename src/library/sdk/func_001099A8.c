/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libmpeg_001095D0.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* sceIpuRestartDMA: from https://github.com/Voicedrew11/kfiv-decomp (src/sce/libipu/libipu.c, MIT); ee-gcc 2.9-991111-01 -O2 -G0 */
#include "common.h"

typedef struct {
    unsigned int d4madr;
    unsigned int d4tadr;
    unsigned int d4qwc;
    unsigned int d4chcr;
    unsigned int d3madr;
    unsigned int d3qwc;
    unsigned int d3chcr;
    unsigned int ipubp;
    unsigned int ipuctrl;
} sceIpuDmaEnv;
void func_001097D0(int chcr);
void func_00109848(int chcr);
void func_001099A8(sceIpuDmaEnv *env)
{
    unsigned int bp = env->ipubp;
    int cmd = bp & 0x7F;
    int n = ((bp >> 16) & 3) + ((bp >> 8) & 0xF);
    int madr = env->d4madr - (n << 4);
    int qwc = env->d4qwc + n;

    if (env->d3madr != 0 && env->d3qwc != 0) {
        *((volatile int *)0x1000B010) = env->d3madr;
        *((volatile int *)0x1000B020) = env->d3qwc;
        func_001097D0(env->d3chcr | 0x100);
    }
    while (*((volatile int *)0x10002010) < 0) {
    }
    *((volatile int *)0x10002000) = cmd;
    while (*((volatile int *)0x10002010) < 0) {
    }
    if (madr != 0 && qwc != 0) {
        *((volatile int *)0x1000B410) = madr;
        *((volatile int *)0x1000B430) = env->d4tadr;
        *((volatile int *)0x1000B420) = qwc;
        func_00109848(env->d4chcr | 0x100);
    }
}
