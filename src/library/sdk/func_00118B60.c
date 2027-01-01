/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libcdvd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* func_00398DA0: from https://github.com/LucasPicoli/god-hand-decomp (src/cod/003984d8.c, MIT); ee-gcc 2.9-991111-01 -O2 -G0 */
#include "common.h"

extern void (*D_00478D00[])(int);
extern int sceSifCheckStatRpc(void *cd);
extern int D_003A4780[];
extern void format_deci2_debug_output(const char *fmt);
extern void func_0010B2D8(int usec);
extern char D_003A5950;
extern int D_003A47B4;
extern char D_004152B0[];
extern volatile int D_003A47B4;
int func_00118B60(int mode)
{
    if (mode == 0) {
        if (D_003A4780[4] > 0)
            format_deci2_debug_output(D_004152B0);
        while (D_003A47B4 || sceSifCheckStatRpc(&D_003A5950))
            func_0010B2D8(4000);
        return 0;
    }
    if (D_003A47B4 || sceSifCheckStatRpc(&D_003A5950))
        return 1;
    return 0;
}
