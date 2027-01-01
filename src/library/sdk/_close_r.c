/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libc.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* _close_r: newlib's libc/reent/closer.c (SCE3010 build: calls close, errno a global); ee-gcc 2.96 -O2 -G0.
   Copyright (c) 1994, 1997 Cygnus Solutions (newlib, see LICENSES/THIRD_PARTY.md) */
#include "common.h"

struct _reent {
    int _errno;
};
extern int D_00587040;
int close(int);
int _close_r(struct _reent *ptr, int fd)
{
    int ret;

    D_00587040 = 0;
    if ((ret = close(fd)) == -1 && D_00587040 != 0)
        ptr->_errno = D_00587040;
    return ret;
}
