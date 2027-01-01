#include "common.h"

s32 func_00191D58(s32, s32, s32);
s32 func_00191F78();
void func_0019DF20(s32, s32, s32);

s32 func_0019ACD0(s32 arg0, s32 arg1)
{
    if (func_00191F78() != 0) {
        return func_00191D58(0, 0xFF000145, arg1);
    }
    func_0019DF20(arg0, 0x1E, arg1);
    return 0;
}
