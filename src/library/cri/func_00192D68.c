#include "common.h"

s32 func_00191080(s32, s32, s32, s32, s32);
void func_00193CD0();
s32 func_00192E08(void *, s32, u8 *, s32);

s32 func_00192D68(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
    s32 stack[4];
    if (func_00191080(arg0, arg1, arg2, arg3, stack) != 0) {
        func_00193CD0(arg0);
        if (stack[0] != 0) {
            func_00192E08(arg0, 0, arg2 - 0x12, arg3 + 0x12);
        }
        return 1;
    }
    return func_00192E08(arg0, arg1, arg2, arg3);
}
