#include "common.h"

void func_001A1668();
void func_001A16F0(s32);
s32 func_001A1778(s32);

s32 func_001A1620(s32 arg0)
{
    s32 temp_s0;

    func_001A1668();
    temp_s0 = func_001A1778(arg0);
    func_001A16F0(arg0);
    return temp_s0;
}
