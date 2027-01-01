#include "common.h"

typedef struct Object {
    u8 pad_00[0x1C70];
    s32 unknown_1C70;
} Object;

typedef struct Object2 {
    u8 pad_00[0xC];
    s32 unknown_0C;
    s32 unknown_10;
    s32 unknown_14;
    s32 unknown_18;
} Object2;

s32 func_00199F18(Object *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4)
{
    s32 temp_v0;
    Object2 *temp_a5;

    temp_a5 = arg0->unknown_1C70 + 0x1038;
    *(s32 *)arg1 = temp_a5->unknown_18;
    *(s32 *)arg3 = (temp_a5->unknown_0C << 0xB);
    *(s32 *)arg2 =
        ((((temp_a5->unknown_0C + temp_a5->unknown_10) << 0xB) + temp_a5->unknown_14) % temp_a5->unknown_18);
    temp_v0 = (temp_a5->unknown_10 << 0xB) + temp_a5->unknown_14;
    *(s32 *)arg4 = temp_v0;
    return temp_v0;
}
