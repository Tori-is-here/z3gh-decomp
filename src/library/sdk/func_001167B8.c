#include "common.h"

extern s32 D_00430800[];
extern s32 D_004305C0[];
extern s32 D_003A4700;

s32 sceSifCallRpc(void *, u32, u32, void *, s32, void *, s32, void *, void *);
void func_0010D420(u32);

s32 func_001167B8(void)
{
    D_00430800[0] = 15;

    if (sceSifCallRpc(D_004305C0, 1, 0, D_00430800, 0x80, D_00430800, 0x80, NULL, NULL) < 0)
        return 0;
    func_0010D420(0x80000019);
    if (D_00430800[3] == 1)
        D_003A4700 = 0;
    return D_00430800[3];
}
