/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libgraph_00100CF8.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* sceGsPutDrawEnv: from https://github.com/Voicedrew11/kfiv-decomp (src/sce/libgraph/graph008.c, MIT); ee-gcc 2.9-991111-01 -O2 -G0 */
#include "common.h"

int format_deci2_debug_output(const char *fmt, ...);
extern char D_004141C8[];
int sceGsPutDrawEnv(void *pkt)
{
    unsigned int count;
    int qwc;

    count = 0;
    while (*((volatile int *)0x1000A000) & 0x100) {
        if (count++ > 0x1000000) {
            format_deci2_debug_output(D_004141C8);
            return -1;
        }
    }
    qwc = *(long long *)pkt & 0x7FFF;
    *((volatile int *)0x1000A020) = qwc + 1;
    if (((unsigned int)pkt & 0x70000000) == 0x70000000)
        *((volatile int *)0x1000A010) = ((unsigned int)pkt & 0xFFFFFFF) | 0x80000000;
    else
        *((volatile int *)0x1000A010) = (unsigned int)pkt & 0xFFFFFFF;
    *((volatile int *)0x1000A000) = 0x101;
    return 0;
}
