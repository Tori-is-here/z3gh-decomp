/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libcdvd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

extern volatile int D_003A47E0[];
extern volatile int D_003A47E4[];
extern volatile int D_003A47A8[];
extern int D_003A4794[];
extern void (*D_00430980[])(int);
extern volatile int D_003A47A0[];
extern volatile int D_003A47B4[];
extern int iSignalSema(int sema);
void func_001180B0(int *data)
{
    D_003A47E0[0] = *data;
    D_003A47E4[0] = D_003A47E0[0];
    if (D_003A47E0[0] == 11) {
        D_003A47E0[0] = 0;
        D_003A47B4[0] = 0;
        return;
    }
    {
        int x = D_003A47A8[0];
        __asm__ volatile("1:");
        iSignalSema(x);
    }
    if (D_003A4794[0] && D_00430980[0]) {
        iSignalSema(D_003A47A0[0]);
    } else {
        D_003A47B4[0] = 0;
    }
    D_003A47E0[0] = 0;
}
