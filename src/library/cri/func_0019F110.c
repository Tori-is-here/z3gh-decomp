#include "common.h"

typedef struct Object {
    u8 pad_00[0x48];
    s32 unknown_48;
} Object;

s32 func_0019F110(Object *arg0, s32 *arg1, s32 *arg2)
{
    s32 temp_v1;

    temp_v1 = arg0->unknown_48;
    if ((temp_v1 != 4) && (temp_v1 != -4) && (temp_v1 != 6) && (temp_v1 != -6)) {
        *arg1 = -1;
        *arg2 = 1;
        return 0;
    }
    return 1;
}
