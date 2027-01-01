#include "common.h"

typedef struct Object {
    u8 pad_00[0x4];
    u32 unknown_04;
    s32 unknown_08;
    u32 unknown_0C;
} Object;

s32 func_001849D8(s32 arg0, s32 arg1)
{
    s32 var_a2;
    u32 temp_v1;
    Object *temp_a0;

    temp_a0 = arg0 + 0x200;
    temp_v1 = temp_a0->unknown_0C + arg1;
    var_a2 = 0;
    if ((u32)temp_a0->unknown_04 >= temp_v1) {
        var_a2 = temp_a0->unknown_08;
        temp_a0->unknown_0C = temp_v1;
        temp_a0->unknown_08 = (s32)(var_a2 + arg1);
    }
    return var_a2;
}
