#include "common.h"

void func_0019DEB0(s32, s32);
s32 func_00191F78(u8 *);
s32 func_00191D58(u8 *, s32);
void func_0019DF20(s32, s32, s32);
void func_0019DF70(s32, s32, s32);

extern s32 D_003DE8E0;

s32 func_0019DDF8(u8 *arg0, s32 arg1, s32 arg2)
{
    if (arg0 == 0) {
        func_0019DEB0(arg1, arg2);
        *(s32 *)((u8 *)&D_003DE8E0 + (arg1 * 4)) = arg2;
    } else {
        if (func_00191F78(arg0) != 0) {
            return func_00191D58(0, -0xFFFEEE);
        }
        func_0019DF20(arg0, arg1, arg2);
        func_0019DF70(arg0, arg1, arg2);
    }
    return 0;
}
