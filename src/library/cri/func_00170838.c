/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sj.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* sjrmt_iop_call33: from https://github.com/new-coke/rez-decomp (src/cri/sjrmt.c, MIT); ee-gcc 2.96 -O2 -G0 */
#include "common.h"

extern int D_00439180[];
extern int D_00439080[];
int func_00167438(int fno, int *in, int nin, int *out, int nout);
int func_00170838(int word0, int word1)
{
    D_00439080[0] = word0;
    D_00439080[1] = word1;
    func_00167438(33, D_00439080, 2, D_00439180, 1);
    return D_00439180[0];
}
