#include "common.h"

s32 func_0019E0E8(s32, s32);
void func_001A1980(s32);
s32 func_001A1AD0(s32);
void func_001A1A48(s32);

s32 func_001A1928(s32 arg0)
{
    s32 temp_s0;
    s32 var_v0;

    var_v0 = func_0019E0E8(arg0, 5);
    if (var_v0 != 0) {
        func_001A1980(arg0);
        temp_s0 = func_001A1AD0(arg0);
        func_001A1A48(arg0);
        var_v0 = temp_s0;
    }
    return var_v0;
}
