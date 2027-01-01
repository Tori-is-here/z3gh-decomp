#include "common.h"

s32 func_00165F98(void);
s32 func_00165FD8(void);

extern s8 D_003C7D99;

s32 func_00166078(void)
{
    if (D_003C7D99 == 1) {
        return func_00165F98() * 2;
    }
    if (D_003C7D99 == 2) {
        return func_00165FD8();
    }
    return 0;
}
