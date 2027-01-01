/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libmpeg_001095D0.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* sceIpuStopDMA: from https://github.com/Voicedrew11/kfiv-decomp (src/sce/libipu/libipu.c, MIT); ee-gcc 2.9-991111-01 -O2 -G0 */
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
void func_001098C0(sceIpuDmaEnv *env)
{
    func_00109848(1);
    env->d4madr = *((volatile int *)0x1000B410);
    env->d4tadr = *((volatile int *)0x1000B430);
    env->d4qwc = *((volatile int *)0x1000B420);
    env->d4chcr = *((volatile int *)0x1000B400);
    while (*((volatile int *)0x10002010) & 0xF0) {
    }
    func_001097D0(0);
    env->d3madr = *((volatile int *)0x1000B010);
    env->d3qwc = *((volatile int *)0x1000B020);
    env->d3chcr = *((volatile int *)0x1000B000);
    env->ipubp = *((volatile int *)0x10002020);
    env->ipuctrl = *((volatile int *)0x10002010);
}
