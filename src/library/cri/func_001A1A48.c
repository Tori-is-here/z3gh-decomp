#include "common.h"

s32 func_001A0848(s32, s32);
s32 func_0018FE38(s32, s32);
s32 func_001A1AC8(s32);
void func_001A0830(s32, s32, s32);

void func_001A1A48(s32 arg0)
{
    if ((func_001A0848(arg0, 6) != 1) && (func_0018FE38(arg0, (*(s32 *)((u8 *)arg0 + 0x1D88))) == 1) &&
        (func_001A1AC8(arg0) != 0)) {
        func_001A0830(arg0, 6, 1);
    }
}
