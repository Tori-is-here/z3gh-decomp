/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libc_00125590.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* isysObjSignalSema: from https://github.com/TheRealestNwah/sotc-decomp (src/xff/KERNEL/vscheduler.c, CC0-1.0); ee-gcc 2.96 -O2 -G0 */
#include "common.h"

extern int D_003A6AB4;
extern int D_003A6AB0;
extern int D_003A3750;
extern void SignalSema(int);
void __malloc_unlock(void)
{
    int *p = &D_003A6AB4;
    if (--*p == 0) {
        D_003A6AB0 = -1;
        SignalSema(D_003A3750);
    }
}
