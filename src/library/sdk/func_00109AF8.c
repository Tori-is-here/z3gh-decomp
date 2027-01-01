/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libipu.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* sceIpuSync: from https://github.com/Voicedrew11/kfiv-decomp (src/sce/libipu/libipu.c, MIT); ee-gcc 2.9-991111-01 -O2 -G0 */
#include "common.h"

int func_00109AF8(int mode, unsigned short timeout)
{
    int r = 0;
    switch (mode) {
    case 0:
        while (*((volatile int *)0x10002010) < 0) {
        }
        r = 0;
        break;
    case 1:
        r = (unsigned)*((volatile int *)0x10002010) >> 31;
        break;
    }
    return r;
}
