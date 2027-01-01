#include "common.h"

typedef struct Object {
    u8 pad_00[0x48];
    s32 unknown_48;
    s32 unknown_4C;
} Object;

s32 func_0019B0C8(Object *arg0)
{
    s32 temp_v1;
    s32 var_a1;

    temp_v1 = arg0->unknown_4C;
    var_a1 = arg0->unknown_48;
    if ((temp_v1 >= 2) && ((temp_v1 < 5) || (temp_v1 == 6))) {
        var_a1 = 2;
    }
    return var_a1;
}
