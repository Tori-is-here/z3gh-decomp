#include "common.h"

extern s32 D_003A30D8;
extern s32 D_0042C8C0[];
extern u32 D_0042C900[];
extern s32 D_0042C940[];

s32 sceSifCallRpc(void *, u32, u32, void *, s32, void *, s32, void *, void *);

u32 func_00112960(s32 arg0)
{
    if (D_003A30D8 < 0)
        return 0;
    D_0042C940[0] = arg0;
    if (sceSifCallRpc(D_0042C8C0, 8, 0, D_0042C940, 4, D_0042C900, 4, NULL, NULL) < 0)
        return 0xFFFFFFFF;
    return D_0042C900[0];
}
