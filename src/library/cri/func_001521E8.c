#include "common.h"

typedef struct Object {
    u8 pad_00[0xE];
    s8 unknown_0E;
    u8 pad_0F[0xD9];
    s32 unknown_E8;
} Object;

s32 func_001521E8(Object *arg0)
{
    s8 var_v0;

    if (arg0->unknown_0E == 1) {
        var_v0 = 2;
        if (arg0->unknown_E8 != 0) {
            return var_v0;
        }
    }
    var_v0 = arg0->unknown_0E;
    return var_v0;
}
