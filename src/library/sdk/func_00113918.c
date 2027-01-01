/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libkernl_00111C50.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* sceSifIsAliveIop: from https://github.com/nathanialf/ico-pc (sce/libkernl/iopreset.c, MIT); ee-gcc 2.9-991111-01 -O2 -G0 */
#include "common.h"

unsigned int sceSifGetReg(unsigned int reg);
int func_00113918(void)
{
    int t = sceSifGetReg(4) & 0x10000;
    return t != 0;
}
