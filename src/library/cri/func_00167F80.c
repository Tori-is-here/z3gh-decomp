#include "common.h"

void func_001675D0(s32, s32);

extern s32 D_0041AC08;

s8 func_00167F80(s32 arg0)
{
    if (arg0 == 0) {
        func_001675D0(arg0, (s32)&D_0041AC08);
        return 0;
    }
    return (*(s8 *)((u8 *)arg0 + 2));
}
