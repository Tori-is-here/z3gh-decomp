/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libkernl/ico_tlbfunc.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* Taken from https://github.com/nathanialf/ico-pc (sce/libkernl/tlbfunc.c, MIT); compiled with ee-gcc 2.9-991111-01 -O2 -G0. */
#include "common.h"

void SetVTLBRefillHandler(int cause, void *handler);
void SetVCommonHandler(int cause, void *handler);
extern char D_00114200[];
extern int D_003A3420[16];
int SetDebugHandler(int cause, int handler)
{
    int old;
    int orig = cause;
    unsigned int err = 0xFFFFFFFF;
    if ((unsigned)(cause - 1) >= 13) {
        return (int)err;
    }
    old = D_003A3420[orig];
    D_003A3420[orig] = handler;
    if ((unsigned)(cause - 1) < 3) {
        SetVTLBRefillHandler(orig, (void *)D_00114200);
    } else {
        SetVCommonHandler(orig, (void *)D_00114200);
    }
    return old;
}
