#include "common.h"

typedef struct Object {
    u8 pad_00[0x1C70];
    s32 unknown_1C70;
} Object;

typedef struct Object2 {
    u8 pad_00[0x14];
    s32 unknown_14;
    s32 unknown_18;
} Object2;

s32 func_001997F0(s32);
s32 func_0019A210(void *, s32, s32);

extern s32 D_0041EC38;

s32 func_0019A2B0(s32 arg0, s32 arg1, Object *arg2)
{
    s32 temp_s0;
    s32 temp_v0;
    Object2 *temp_s1;

    temp_v0 = arg2->unknown_1C70;
    temp_s0 = temp_v0 + 0x1038;
    temp_s1 = temp_v0 + 0xFC8;
    func_001997F0(temp_s0);
    if ((temp_s1->unknown_14 != 0) && ((*(s32 *)((u8 *)temp_s0 + 0x10)) == 0)) {
        temp_s1->unknown_18 = 1;
        func_0019A210((void *)temp_s0, (s32)&D_0041EC38, 0x10);
        (*(s32 *)((u8 *)temp_s0 + 0x14)) = (s32)(*(s32 *)((u8 *)temp_s0 + 0x18));
        func_001997F0(temp_s0);
    }
    return 1;
}
