#include "common.h"

void func_00169110(s32, s32);

extern s32 D_0041B110;

s32 func_00169A20(s32 arg0)
{
    if (arg0 == 0) {
        func_00169110(arg0, (s32)&D_0041B110);
        return 0;
    }
    return (*(s32 *)((u8 *)arg0 + 0x1C));
}
