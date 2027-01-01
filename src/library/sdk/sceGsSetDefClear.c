/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libgraph/ico_graph007.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* Taken from https://github.com/nathanialf/ico-pc (sce/libgraph/graph007.c, MIT); compiled with ee-gcc 2.9-991111-01 -O2 -G0. */
#include "common.h"

typedef struct {
    unsigned long long test_1;
    unsigned long long test_1_addr;
    unsigned long long prim;
    unsigned long long prim_addr;
    unsigned long long rgbaq;
    unsigned long long rgbaq_addr;
    unsigned long long xyz2_0;
    unsigned long long xyz2_0_addr;
    unsigned long long xyz2_1;
    unsigned long long xyz2_1_addr;
    unsigned long long test_1r;
    unsigned long long test_1r_addr;
} sceGsClear;
typedef unsigned long long u_long128;
int sceGsSetDefClear(sceGsClear *cl, short ztst, short x, short y, short w, short h, unsigned char r,
                     unsigned char g, unsigned char b, unsigned char a, unsigned int z)
{
    cl->test_1_addr = 0x47;
    cl->test_1 = 0x00030000;
    cl->prim_addr = 0;
    cl->prim = 6;
    cl->rgbaq_addr = 1;
    cl->rgbaq = (u_long128)r | ((u_long128)g << 8) | ((u_long128)b << 16) | ((u_long128)a << 24) |
                ((u_long128)0x3F800000 << 32);
    cl->xyz2_0_addr = 5;
    cl->xyz2_0 = (u_long128)(x << 4) | ((u_long128)(y << 4) << 16) | ((u_long128)z << 32);
    cl->xyz2_1_addr = 5;
    cl->xyz2_1 = (u_long128)((x + w) << 4) | ((u_long128)((y + h) << 4) << 16) | ((u_long128)z << 32);
    cl->test_1r_addr = 0x47;
    if (ztst) {
        cl->test_1r = ((u_long128)(ztst & 3) << 17) | 0x00010000;
    } else {
        cl->test_1r = 0x00030000;
    }
    __asm__ __volatile__("sync");
    return 6;
}
