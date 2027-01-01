/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libmc.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

s32 PollSema(s32);
s32 SignalSema(s32);
s32 WaitSema(s32);
extern s32 D_003A6348;
extern s32 D_003A634C;
extern s32 D_003A6350;
extern s32 D_00432200;
s32 func_0011A658(s32 arg0, s32 *arg1, s32 *arg2)
{
    s32 temp_s0;
    void *new_var;
    s32 var_s0;
    if (D_003A6348 == 0) {
        return -1;
    }
    var_s0 = 0;
    var_s0 = PollSema(D_003A6350) < var_s0;
    new_var = (void *)0;
    if ((arg0 == 0) && (var_s0 != 0)) {
        var_s0 = 0;
        WaitSema(D_003A6350);
    }
    temp_s0 = var_s0 == 0;
    if (arg1 != new_var) {
        *arg1 = D_003A6348;
    }
    if (temp_s0 != 0) {
        D_003A6348 = 0;
        if (arg2 != ((void *)0)) {
            *arg2 = D_00432200;
        }
        SignalSema(D_003A634C);
    }
    return temp_s0;
}
