/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libkernl/ico_deci2.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* Taken from https://github.com/nathanialf/ico-pc (sce/libkernl/deci2.c, MIT); compiled with ee-gcc 2.9-991111-01 -O2 -G0. */
/* derived name */
#include "common.h"

/* the work area sceDeci2Open hands the kernel, through its uncached alias.
   Each call hands the kernel a block of four argument words, addresses
   included. */
#define deci2Buffer D_004290D0
extern char deci2Buffer[36];
int sceDeci2Open(unsigned short protocol, void *opt, void *handler)
{
    int args[4];
    args[0] = protocol;
    args[1] = (int)opt;
    args[2] = (int)handler;
    args[3] = (int)deci2Buffer | 0x20000000;
    return Deci2Call(1, args);
}
