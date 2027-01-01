#include "common.h"

typedef struct Object {
    u8 pad_00[0x10];
    s32 unknown_10;
} Object;

s32 func_001A0FD8(Object *arg0)
{
    s32 *var_a0;
    s32 temp_a1;
    s32 temp_v0;
    s32 var_a2;
    s32 var_v1;

    temp_a1 = arg0->unknown_10;
    var_a2 = 0;
    if (temp_a1 > 0) {
        var_a0 = (u8 *)arg0 + 0x18;
        var_v1 = temp_a1;
        do {
            temp_v0 = *var_a0;
            var_a0 = (s32 *)((u8 *)var_a0 + 4);
            var_v1 -= 1;
            var_a2 += temp_v0;
        } while (var_v1 != 0);
    }
    return var_a2 / temp_a1;
}
