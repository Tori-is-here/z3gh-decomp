#include "common.h"

void func_0016BC30(s32, s32);

extern s32 D_0041B6F0;

s32 func_0016C398(s32 arg0)
{
    if (arg0 == 0) {
        func_0016BC30(arg0, (s32)&D_0041B6F0);
        return 0;
    }
    return (*(s32 *)((u8 *)arg0 + 0x14));
}
