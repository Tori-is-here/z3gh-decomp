/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_0017EBE8(s32, s32 *);
s32 func_00191D58(s32, s32);
s32 func_00192258();
extern s32 D_003DEB08;
extern s32 D_00446298;
unsigned int func_001921E8(void)
{
    if (func_00192258() != 0) {
    loop_1:
        goto loop_1;
    }
    if (func_0017EBE8(8, &D_00446298) != 0) {
        func_00191D58(0, 0xFF000D01);
        return;
    }
    D_003DEB08 = 0;
}
