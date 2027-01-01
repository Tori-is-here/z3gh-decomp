#include "common.h"

typedef struct Object {
    u8 pad_00[0x12B8];
    s32 unknown_12B8;
} Object;

typedef struct Object2 {
    u8 pad_00[0x4];
    s32 unknown_04;
    s32 unknown_08;
} Object2;

s32 func_0019CF98(s32 arg0, s32 arg1)
{
    Object *temp_a0;
    Object2 *temp_a0_2;

    temp_a0 = arg0 + (arg1 * 0x74);
    temp_a0_2 = (u8 *)temp_a0 + 0x12B8;
    if (!(temp_a0->unknown_12B8 != 0)) {
        return 0;
    }
    return temp_a0_2->unknown_08 >= temp_a0_2->unknown_04;
}
