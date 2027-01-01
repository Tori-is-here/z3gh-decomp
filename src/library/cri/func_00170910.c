/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sj.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* sjrmt_get_uuid: from https://github.com/new-coke/rez-decomp (src/cri/sjrmt.c, MIT); ee-gcc 2.96 -O2 -G0 */
#include "common.h"

extern int D_00439180[];
extern int D_00439080[];
extern int D_00439040[];
int func_00167438(int fno, int *in, int nin, int *out, int nout);
int *func_00170910(void *sj)
{
    D_00439080[0] = (int)sj;
    func_00167438(36, D_00439080, 1, D_00439180, 4);
    D_00439040[0] = D_00439180[0];
    D_00439040[1] = D_00439180[1];
    D_00439040[2] = D_00439180[2];
    D_00439040[3] = D_00439180[3];
    return D_00439040;
}
