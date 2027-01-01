#include "common.h"

void func_0017EEB8(u8 *, s32, s32);
s32 func_0017EF68(s32 *);
s32 func_0017ED98(s32, s32);

extern u8 *D_003DCC38;

s32 func_0017EE20(s32 *arg0, s32 arg1, s32 arg2)
{
    if (arg0 == 0) {
        func_0017EEB8(D_003DCC38, arg1, arg2);
    } else {
        if (func_0017EF68(arg0) != 0) {
            return func_0017ED98(0, -0xFDFEFF);
        }
        func_0017EEB8((u8 *)((u8 *)arg0 + 4), arg1, arg2);
    }
    return 0;
}
