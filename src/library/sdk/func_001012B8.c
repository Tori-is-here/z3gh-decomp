/* Based on sceGsSetDefDrawEnv.c: */
/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libgraph/ico_graph006.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* Taken from https://github.com/nathanialf/ico-pc (sce/libgraph/graph006.c, MIT); compiled with ee-gcc 2.9-991111-01 -O2 -G0. */
#include "common.h"

typedef struct DrawEnv {
    s64 frame;
    s64 frame_addr;
    s64 zbuf;
    s64 zbuf_addr;
    s64 xyoffset;
    s64 xyoffset_addr;
    s64 scissor;
    s64 scissor_addr;
    s64 prmodecont;
    s64 prmodecont_addr;
    s64 colclamp;
    s64 colclamp_addr;
    s64 dthe;
    s64 dthe_addr;
    s64 test;
    s64 test_addr;
} DrawEnv;

s16 sceGszbufaddr(s16, s16, s16);

s32 func_001012B8(DrawEnv *env, s16 psm, s16 w, s16 h, s16 ztst, s16 zpsm)
{
    env->frame_addr = 0x4D;
    env->frame = ((s64)((w >> 6) & 0x3F) << 16) | ((s64)(psm & 0xF) << 24);
    env->zbuf_addr = 0x4F;
    if (ztst == 0) {
        env->zbuf = (s64)(s16)sceGszbufaddr(psm, w, h) | ((s64)(zpsm & 0xF) << 24) | ((s64)1 << 32);
    } else {
        env->zbuf = (s64)(s16)sceGszbufaddr(psm, w, h) | ((s64)(zpsm & 0xF) << 24);
    }
    env->xyoffset_addr = 0x19;
    env->xyoffset = (((s64)0x800 - (s16)(w >> 1)) << 4) | (((s64)0x800 - (s16)(h >> 1)) << 36);
    env->scissor_addr = 0x41;
    env->scissor = ((s64)(w - 1) << 16) | ((s64)(h - 1) << 48);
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
    env->test_addr = 0x48;
    if (ztst) {
        env->test = ((s64)(ztst & 3) << 17) | 0x10000;
    } else {
        env->test = 0x30000;
    }
    __asm__ __volatile__("sync");
    return 8;
}
