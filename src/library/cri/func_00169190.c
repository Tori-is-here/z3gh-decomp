#include "common.h"

void func_001661B8(s32);
s32 func_00166450(s32, s32, s32);

s32 func_00169190(void *arg0)
{
    s32 temp_s0;
    s32 var_v0;

    func_001661B8(0x4000);
    temp_s0 = func_00166450((*(s32 *)((u8 *)arg0 + 0x18)), 1, arg0 + 0x14);
    func_001661B8(0x4001);
    var_v0 = 0;
    if (temp_s0 >= 0) {
        var_v0 = (*(s32 *)((u8 *)arg0 + 0x14)) != 1;
    }
    return var_v0;
}
