/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sj.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* SJRMT_GetNumData: from https://github.com/LucasPicoli/god-hand-decomp (src/cod/0033adc0.c, MIT); ee-gcc 2.96 -O2 -G0 */
#include "common.h"

extern int D_00439080[2];
extern int D_00439180[1];
extern int func_00167438(int cmd, void *in, int nin, void *out, int nout);
int func_00170AC0(int a, int b)
{
    D_00439080[0] = a;
    D_00439080[1] = b;
    func_00167438(0x29, D_00439080, 2, D_00439180, 1);
    return D_00439180[0];
}
