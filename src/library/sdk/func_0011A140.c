/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libmc.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* sceMcMkdir: from https://github.com/Voicedrew11/kfiv-decomp (src/sce/libmc/libmc.c, MIT); ee-gcc 2.9-991111-01 -O2 -G0 */
#include "common.h"

int func_0011A018(int port, int slot, char *name, int flags);
extern int D_003A6348;
int func_0011A140(int port, int slot, char *name)
{
    int ret = func_0011A018(port, slot, name, 0x40);
    if (ret == 0) {
        D_003A6348 = 0xB;
    }
    return ret;
}
