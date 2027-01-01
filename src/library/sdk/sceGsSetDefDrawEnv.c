/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libgraph/ico_graph006.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* Taken from https://github.com/nathanialf/ico-pc (sce/libgraph/graph006.c, MIT); compiled with ee-gcc 2.9-991111-01 -O2 -G0. */
#include "common.h"

typedef struct {
    long long frame;
    long long frame_addr;
    long long zbuf;
    long long zbuf_addr;
    long long xyoffset;
    long long xyoffset_addr;
    long long scissor;
    long long scissor_addr;
    long long prmodecont;
    long long prmodecont_addr;
    long long colclamp;
    long long colclamp_addr;
    long long dthe;
    long long dthe_addr;
    long long test;
    long long test_addr;
} sceGsDrawEnv;
short sceGszbufaddr(short psm, short width, short height);
typedef long long s_long128;
int sceGsSetDefDrawEnv(sceGsDrawEnv *env, short psm, short w, short h, short ztst, short zpsm)
{
    env->frame_addr = 0x4C;
    env->frame = ((s_long128)(((w + 0x3F) >> 6) & 0x3F) << 16) | ((s_long128)(psm & 0xF) << 24);
    env->zbuf_addr = 0x4E;
    if (ztst == 0) {
        env->zbuf = (s_long128)(short)sceGszbufaddr(psm, w, h) | ((s_long128)(zpsm & 0xF) << 24) |
                    ((s_long128)1 << 32);
    } else {
        env->zbuf = (s_long128)(short)sceGszbufaddr(psm, w, h) | ((s_long128)(zpsm & 0xF) << 24);
    }
    env->xyoffset_addr = 0x18;
    env->xyoffset =
        (((s_long128)0x800 - (short)(w >> 1)) << 4) | (((s_long128)0x800 - (short)(h >> 1)) << 36);
    env->scissor_addr = 0x40;
    env->scissor = ((s_long128)(w - 1) << 16) | ((s_long128)(h - 1) << 48);
    env->prmodecont_addr = 0x1A;
    env->prmodecont |= 1;
    env->colclamp_addr = 0x46;
    env->colclamp |= 1;
    env->dthe_addr = 0x45;
    if (psm & 2) {
        env->dthe |= 1;
    } else {
        env->dthe &= ~1;
    }
    env->test_addr = 0x47;
    if (ztst) {
        env->test = ((s_long128)(ztst & 3) << 17) | 0x00010000;
    } else {
        env->test = 0x00030000;
    }
    __asm__ __volatile__("sync");
    return 8;
}
