#include "common.h"

s32 func_00118B60(s32);
void func_001661B8(s32);

s32 func_00165F98(void)
{
    s32 temp_s0;

    func_001661B8(0x2300);
    temp_s0 = func_00118B60(1);
    func_001661B8(0x2301);
    return temp_s0;
}
