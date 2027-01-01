#include "common.h"

s32 func_001A0878(s32, s32);
s32 func_0018FE78(s32, s32);
s32 func_001A1A00(s32);
void func_001A0860(s32, s32, s32);

void func_001A1980(s32 arg0)
{
    if ((func_001A0878(arg0, 6) != 1) && (func_0018FE78(arg0, (*(s32 *)((u8 *)arg0 + 0x1D88))) == 1) &&
        (func_001A1A00(arg0) != 0)) {
        func_001A0860(arg0, 6, 1);
    }
}
