#include "common.h"

void func_001661B8(s32);
s32 func_00166398(s32, s64, s32);

s32 func_00169670(s32 arg0)
{
    s32 temp_s0;
    s32 temp_s0_2;

    func_001661B8(0x4700);
    temp_s0 = func_00166398(arg0, 0, 0);
    func_001661B8(0x4701);
    if (!(temp_s0 >= 0)) {
        return 0;
    }
    func_001661B8(0x4800);
    temp_s0_2 = func_00166398(arg0, 0, 2);
    func_001661B8(0x4801);
    return (temp_s0_2 >= 0) ? temp_s0_2 : 0;
}
