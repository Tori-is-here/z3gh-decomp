/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libgraph.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* sceGsPutDispEnv: from https://github.com/Voicedrew11/kfiv-decomp (src/sce/libgraph/graph004.c, MIT); ee-gcc 2.9-991111-01 -O2 -G0 */
#include "common.h"

typedef struct {
    short inter;
    short omode;
    short ffmd;
    short version;
    int intcUsed;
    int handler;
} sceGsGParam;
sceGsGParam *sceGsGetGParam(void);
void func_00100880(void *disp)
{
    long *s = (long *)disp;
    if (sceGsGetGParam()->version == 1) {
        *((volatile long *)0x12000000) = s[0];
        *((volatile long *)0x12000070) = s[2];
        *((volatile long *)0x12000080) = s[3];
        *((volatile long *)0x120000C0) = s[4];
    } else {
        *((volatile long *)0x12000000) = s[0];
        *((volatile long *)0x12000020) = s[1];
        *((volatile long *)0x12000090) = s[2];
        *((volatile long *)0x120000A0) = s[3];
        *((volatile long *)0x120000E0) = s[4];
    }
}
