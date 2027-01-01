#include "common.h"

void func_00155CF8(s32, s32, s32, s32, s32, s32);

extern s32 D_003B9320;

void func_00155C08(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
    func_00155CF8(arg0, arg1, arg2, arg3, (s32)&D_003B9320 & ~0x3F, 0x800);
}
