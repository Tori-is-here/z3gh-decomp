/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sj.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* sjrmt_reset: from https://github.com/new-coke/rez-decomp (src/cri/sjrmt.c, MIT); ee-gcc 2.96 -O2 -G0 */
#include "common.h"

extern int D_00439080[];
int func_00167438(int fno, int *in, int nin, int *out, int nout);
void func_00170980(void *sj)
{
    D_00439080[0] = (int)sj;
    func_00167438(37, D_00439080, 1, 0, 0);
}
