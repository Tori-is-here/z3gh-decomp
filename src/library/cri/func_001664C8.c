#include "common.h"

void format_deci2_debug_output(s32 *, s32);
s32 func_0010F5E8(s32, s32);
void func_001662A0();
void func_001662D8();
extern s32 D_0041A780;

s32 func_001664C8(s32 arg0, s32 arg1)
{
    s32 temp_v0;

    func_001662A0();
    temp_v0 = func_0010F5E8(arg0, arg1);
    if (temp_v0 < 0) {
        format_deci2_debug_output(&D_0041A780, temp_v0);
    }
    func_001662D8();
    return temp_v0;
}
