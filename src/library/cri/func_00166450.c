#include "common.h"

void format_deci2_debug_output(s32 *, s32);
s32 func_00110160(s32, s32, s32);
void func_001662A0();
void func_001662D8();
extern s32 D_0041A760;

s32 func_00166450(s32 arg0, s32 arg1, s32 arg2)
{
    s32 temp_v0;

    func_001662A0();
    temp_v0 = func_00110160(arg0, arg1, arg2);
    if (temp_v0 < 0) {
        format_deci2_debug_output(&D_0041A760, temp_v0);
    }
    func_001662D8();
    return temp_v0;
}
