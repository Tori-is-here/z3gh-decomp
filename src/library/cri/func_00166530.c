#include "common.h"

void format_deci2_debug_output(s32 *, s32);
s32 func_0010F878(s32);
void func_001662A0();
void func_001662D8();
extern s32 D_0041A7A0;

s32 func_00166530(s32 arg0)
{
    s32 temp_v0;

    func_001662A0();
    temp_v0 = func_0010F878(arg0);
    if (temp_v0 < 0) {
        format_deci2_debug_output(&D_0041A7A0, temp_v0);
    }
    func_001662D8();
    return temp_v0;
}
