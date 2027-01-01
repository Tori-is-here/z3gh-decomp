#include "common.h"

s32 func_0019EB10(s32);
s32 func_00191D58(u8 *, s32);

s32 func_0019EAD0(s32 arg0)
{
    s32 var_v0;

    var_v0 = func_0019EB10(arg0);
    if (var_v0 != 0) {
        func_00191D58(arg0, -0xFFFDDE);
        return 1;
    }
    return var_v0;
}
