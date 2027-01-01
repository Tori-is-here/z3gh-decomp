/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libmc.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

extern int D_00430C40[];
extern int D_00430CC0[];
extern int D_00432200[];
extern char D_00415498[];
void func_00119E88(void *);
int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);
int format_deci2_debug_output(const char *, ...);
int func_0011A8F8(void)
{
    if (sceSifCallRpc(D_00430C40, 0x35, 0, D_00430CC0, 0x30, D_00432200, 4, func_00119E88, 0) != 0) {
        format_deci2_debug_output(D_00415498);
        return -0x5B;
    }
    return D_00432200[0];
}
