#include "common.h"

typedef struct Object {
    u8 pad_00[0x8];
    s32 unknown_08;
    u8 pad_0C[0x38];
    s32 unknown_44;
    u8 pad_48[0x4];
    s32 unknown_4C;
} Object;

s32 func_0018AA00(s32);
s32 func_0018C680(s32);

void func_0018BD20(Object *arg0)
{
    s32 temp_a0;
    s32 temp_v0;

    temp_v0 = arg0->unknown_44;
    if ((temp_v0 != 0) && (func_0018C680(temp_v0) != 0)) {
        arg0->unknown_08 = 4;
    }
    temp_a0 = arg0->unknown_4C;
    if ((temp_a0 != 0) && (func_0018AA00(temp_a0) == 1)) {
        arg0->unknown_08 = 4;
    }
}
