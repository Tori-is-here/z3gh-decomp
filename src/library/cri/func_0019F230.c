#include "common.h"

s32 func_00191D58(s32, s32, s32);
s32 func_00191F78();
void func_0019DF20(s32, s32, s32);
void func_0019F508(s32, s32, s32);

s32 func_0019F230(s32 arg0, s32 arg1)
{
    if (func_00191F78() != 0) {
        return func_00191D58(0, 0xFF000123, 4);
    }
    func_0019F508(arg0, arg1, 4);
    func_0019DF20(arg0, 0xF, 4);
    return 0;
}
