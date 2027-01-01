/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libkernl_00111C50.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* sceSifLoadModule: from https://github.com/nathanialf/ico-pc (sce/libkernl/eeloadfile.c, MIT); ee-gcc 2.9-991111-01 -O2 -G0 */
#include "common.h"

int func_00113238(void *name, int arglen, int args, int ret, int rpcno);
int func_00113460(void *name, int arglen, int args)
{
    int local;
    return func_00113238(name, arglen, args, (int)&local, 0);
}
