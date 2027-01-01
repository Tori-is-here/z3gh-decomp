#include "common.h"

void func_00169110(s32, s32);

extern s32 D_0041B110;

s32 func_00169988(s32 arg0, s32 arg1, s32 arg2)
{
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;

    if (arg0 == 0) {
        func_00169110(arg0, (s32)&D_0041B110);
        return 0;
    }
    if (arg2 == 0) {
        (*(s32 *)((u8 *)arg0 + 0x1C)) = arg1;
    } else {
        if (arg2 == 2) {
            (*(s32 *)((u8 *)arg0 + 0x1C)) = (s32)((*(s32 *)((u8 *)arg0 + 0x10)) + arg1);
            goto block_10;
        }
        if (arg2 != 1) {
            goto block_10;
        }
        (*(s32 *)((u8 *)arg0 + 0x1C)) = (s32)((*(s32 *)((u8 *)arg0 + 0x1C)) + arg1);
        goto block_10;
    }
block_10:
    temp_v0_2 = (*(s32 *)((u8 *)arg0 + 0x1C));
    (*(s32 *)((u8 *)arg0 + 0x28)) = 0;
    temp_v0_3 = (temp_v0_2 >= (*(s32 *)((u8 *)arg0 + 0x10))) ? (*(s32 *)((u8 *)arg0 + 0x10)) : temp_v0_2;
    temp_v0 = (temp_v0_3 < 0) ? 0 : temp_v0_3;
    (*(s32 *)((u8 *)arg0 + 0x1C)) = temp_v0;
    return temp_v0;
}
