#include "common.h"

typedef struct Object {
    u8 pad_00[0x80];
    s32 unknown_80;
    s32 unknown_84;
} Object;

s32 func_001856C0(Object *arg0)
{
    s32 temp_a1;
    s32 temp_v0;
    s32 var_a0;

    temp_v0 = arg0->unknown_80;
    temp_a1 = arg0->unknown_84;
    var_a0 = temp_a1 + 1;
    if (temp_a1 >= temp_v0) {
        var_a0 = ((temp_v0 ^ temp_a1) == 0) ? temp_a1 : 0;
    }
    return var_a0;
}
