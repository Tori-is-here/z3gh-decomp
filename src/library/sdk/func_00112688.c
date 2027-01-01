#include "common.h"

s32 sceSifCallRpc(void *, u32, u32, void *, s32, void *, s32, void *, void *);

extern s32 D_003A30D8;
extern s32 D_0042C8C0;
extern s32 D_0042C900;
extern s32 D_0042C940;

s32 func_00112688(s32 arg0)
{
    if (D_003A30D8 < 0) {
        return 0;
    }
    D_0042C940 = arg0;
    if (sceSifCallRpc(&D_0042C8C0, 2, 0, &D_0042C940, 4, &D_0042C900, 4, 0, 0) < 0) {
        return -1;
    }
    return D_0042C900;
}
