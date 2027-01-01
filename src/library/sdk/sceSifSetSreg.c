/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libkernl/kfiv_sifcmd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* Taken from https://github.com/Voicedrew11/kfiv-decomp (src/sce/libkernl/sifcmd.c, MIT); compiled with ee-gcc 2.9-991111-01 -O2 -G0. */
#include "common.h"

#define cmdSreg D_004297C0
/* derived name */
extern int cmdSreg[32];
int sceSifSetSreg(int reg, int val)
{
    cmdSreg[reg] = val;
    return val;
}
