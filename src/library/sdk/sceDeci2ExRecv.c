/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libkernl/ico_deci2.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* Taken from https://github.com/nathanialf/ico-pc (sce/libkernl/deci2.c, MIT); compiled with ee-gcc 2.9-991111-01 -O2 -G0. */
#include "common.h"

int sceDeci2ExRecv(int s, void *buf, unsigned short len)
{
    int args[4];
    args[0] = s;
    args[1] = (int)buf;
    args[2] = len;
    return Deci2Call(-5, args);
}
