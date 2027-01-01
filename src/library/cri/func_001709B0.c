/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sj.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* sjrmt_get_chunk: from https://github.com/new-coke/rez-decomp (src/cri/sjrmt.c, MIT); ee-gcc 2.96 -O2 -G0 */
#include "common.h"

typedef struct SjChunk {
    char *data;
    int len;
} SjChunk;
struct SjChunk;
extern int D_00439180[];
extern int D_00439080[];
int func_00167438(int fno, int *in, int nin, int *out, int nout);
void func_001709B0(void *sj, int id, int nbyte, SjChunk *ck)
{
    D_00439080[0] = (int)sj;
    D_00439080[1] = id;
    D_00439080[2] = nbyte;
    func_00167438(38, D_00439080, 3, D_00439180, 2);
    ck->data = (char *)D_00439180[0];
    ck->len = D_00439180[1];
}
