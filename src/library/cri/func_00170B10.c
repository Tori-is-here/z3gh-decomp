/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sj.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* sjrmt_is_get_chunk: from https://github.com/new-coke/rez-decomp (src/cri/sjrmt.c, MIT); ee-gcc 2.96 -O2 -G0 */
#include "common.h"

extern int D_00439180[];
extern int D_00439080[];
int func_00167438(int fno, int *in, int nin, int *out, int nout);
int func_00170B10(void *sj, int id, int nbyte, int *rbyte)
{
    D_00439080[0] = (int)sj;
    D_00439080[1] = id;
    D_00439080[2] = nbyte;
    func_00167438(42, D_00439080, 3, D_00439180, 1);
    *rbyte = D_00439180[1];
    return D_00439180[0];
}
