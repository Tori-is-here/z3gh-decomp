/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

typedef struct {
    unsigned char pad[0x3C];
    void (*step)(void *, char *, int, int *);
} SfdAdxCtx_8578;
int func_0018D710(void *h, char **addr, int *size);
int func_0018D758(void *h, int n);
int func_0018CC80(unsigned char *h, int *out)
{
    char *addr;
    int size;
    int result;
    SfdAdxCtx_8578 *ctx;
    int ret;
    *out = 0;
    ctx = (SfdAdxCtx_8578 *)*(int *)(h + 0x1CB4);
    if ((ret = func_0018D710(h, &addr, &size)) != 0)
        return ret;
    *out = size;
    ctx->step(h, addr, size, &result);
    return func_0018D758(h, result);
}
