/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libgraph_00100CF8.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* sceGsSyncV: from https://github.com/Voicedrew11/kfiv-decomp (src/sce/libgraph/graph011.c, MIT); ee-gcc 2.9-991111-01 -O2 -G0 */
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
void func_0010A6F0(void);
long long func_0010A780(void);
int sceGsSyncV_00100DE0(int mode)
{
    sceGsGParam *gp = sceGsGetGParam();
    long c;

    if (gp->intcUsed == 0) {
        func_0010A6F0();
        if (gp->inter != 1) {
            return 1;
        }
        return (int)((*((volatile unsigned long *)0x12001000) >> 13) & 1);
    }
    c = func_0010A780();
    c = (c >> 13) & 1;
    if (gp->inter != 1) {
        return 1;
    }
    return (int)c;
}
