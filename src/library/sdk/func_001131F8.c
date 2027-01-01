/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libkernl_00111C50.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* sceSifLoadModuleBuffer: from https://github.com/nathanialf/ico-pc (sce/libkernl/eeloadfile.c, MIT); ee-gcc 2.9-991111-01 -O2 -G0 */
#include "common.h"

int func_00112C28(void *addr, int arglen, int args, void *ret);
void func_001131F8(void *addr, int arglen, int args)
{
    int local[4];
    func_00112C28(addr, arglen, args, &local);
}
