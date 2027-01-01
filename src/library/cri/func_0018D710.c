/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct {
    char *data;
    int len;
} SfdCk;
typedef struct {
    SfdCk ck0;
    SfdCk ck1;
    int pad[4];
} SfdBufStat;
int func_0018F188(void *sfd, int index, SfdBufStat *stat);
int func_0018D710(char *h, char **addr, int *size)
{
    SfdBufStat stat;
    int ret = func_0018F188(h, *(int *)(h + 0x1CBC), &stat);
    *addr = stat.ck0.data;
    *size = stat.ck0.len;
    return ret;
}
