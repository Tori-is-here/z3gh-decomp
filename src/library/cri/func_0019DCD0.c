#include "common.h"

typedef struct Object {
    u8 pad_00[0x14];
    s32 unknown_14;
} Object;

typedef struct Object2 {
    u8 pad_00[0x12D0];
    s32 unknown_12D0;
} Object2;

typedef struct Object3 {
    u8 pad_00[0x20];
    s32 unknown_20;
} Object3;

s32 func_0019DCD0(s32 arg0)
{
    Object2 *element1;
    Object3 *element2;
    s32 temp_v0;
    Object *temp_a1;

    temp_a1 = arg0 + 0x1BE0;
    element1 = arg0 + (temp_a1->unknown_14 * 0x74);
    element2 = (u8 *)temp_a1 + (element1->unknown_12D0 * 0x44);
    temp_v0 = element2->unknown_20;
    if (temp_v0 < 0) {
        return -1;
    }
    return temp_v0;
}
