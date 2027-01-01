/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/sdk/libmc.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
#include "common.h"

extern u8 D_00430C40[];
extern s32 D_00430CC0[];
extern u8 D_00432200[];
extern s32 D_003A634C;
extern s32 D_003A6348;
void func_00119E88(void *);
int PollSema(int);
int SignalSema(int);
int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);
s32 func_00119E98(s32 a0)
{
    u8 *cd = D_00430C40;

    if (*(s32 *)(cd + 0x24) == 0) {
        return -0x64;
    }
    if (PollSema(D_003A634C) < 0) {
        return -0xC8;
    }
    D_00430CC0[5] = a0;
    if (sceSifCallRpc(cd, 0x14, 1, D_00430CC0, 0x30, D_00432200, 4, func_00119E88, 0) != 0) {
        SignalSema(D_003A634C);
        return -0x5B;
    }
    D_003A6348 = 0x14;
    return 0;
}
