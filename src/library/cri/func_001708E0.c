#include "common.h"

s32 func_00167438(s32, s32, s32, s32, s32);

extern s32 D_00439080;

void func_001708E0(s32 arg0)
{
    D_00439080 = arg0;
    func_00167438(0x23, (s32)&D_00439080, 1, 0, 0);
}
