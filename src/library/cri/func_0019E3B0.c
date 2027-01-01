#include "common.h"

s32 func_00191D58(s32, s32, s32);
s32 func_00191F78();
void func_0019E430(s32, s32, s32);

s32 func_0019E3B0(s32 arg0, s32 arg1, s32 arg2)
{
    if (func_00191F78() != 0) {
        return func_00191D58(0, 0xFF000117, arg2);
    }
    func_0019E430(arg0, arg1, arg2);
    return 0;
}
