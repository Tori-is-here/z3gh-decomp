#include "common.h"

void func_001675D0(s32, s32);

extern s32 D_0041AC08;

s32 func_00167C08(s32 arg0, s32 arg1, s32 arg2)
{
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;

    if (arg0 == 0) {
        func_001675D0(arg0, (s32)&D_0041AC08);
        return 0;
    }
    if (arg2 == 0) {
        (*(s32 *)((u8 *)arg0 + 0xC)) = arg1;
    } else {
        if (arg2 == 2) {
            (*(s32 *)((u8 *)arg0 + 0xC)) = (s32)((*(s32 *)((u8 *)arg0 + 8)) + arg1);
            goto block_10;
        }
        if (arg2 != 1) {
            goto block_10;
        }
        (*(s32 *)((u8 *)arg0 + 0xC)) = (s32)((*(s32 *)((u8 *)arg0 + 0xC)) + arg1);
        goto block_10;
    }
block_10:
    temp_v0_2 = (*(s32 *)((u8 *)arg0 + 0xC));
    (*(s32 *)((u8 *)arg0 + 0x14)) = 0;
    temp_v0_3 = (temp_v0_2 >= (*(s32 *)((u8 *)arg0 + 8))) ? (*(s32 *)((u8 *)arg0 + 8)) : temp_v0_2;
    temp_v0 = (temp_v0_3 < 0) ? 0 : temp_v0_3;
    (*(s32 *)((u8 *)arg0 + 0xC)) = temp_v0;
    return temp_v0;
}
