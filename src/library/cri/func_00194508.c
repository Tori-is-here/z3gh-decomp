/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/sfd.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 func_001820B8(s32, s32 *);
s32 func_00191D58(s32, s32);
s32 func_001945E8();
s32 func_00199ED0();
s32 memset(s32 *, s32, s32);
extern s32 D_003DEB10;
extern s32 D_00446948;
extern s32 D_0044A988;
extern s32 D_0044A9B0;
extern s32 D_0044A9B8;
s32 func_00194508(void)
{
    s32 temp_v0;
    func_00199ED0();
    if (func_001945E8() != 0) {
    loop_1:
        goto loop_1;
    }
    temp_v0 = func_001820B8(8, &D_00446948);
    if (temp_v0 != 0) {
        return func_00191D58(0, (!((temp_v0 ^ 0xFF03FF05) != 0)) ? (0xFF000F13) : (0xFF000F01));
    }
    memset(&D_0044A988, 0, 0x24);
    memset(&D_0044A9B0, 0, 8);
    memset(&D_0044A9B8, 0, 0x40);
    D_003DEB10 = 0;
    return 0;
}
