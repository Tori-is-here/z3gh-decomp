#include "common.h"

typedef struct Object {
    u8 pad_00[0x2C];
    s32 unknown_2C;
} Object;

s32 func_001522B8(Object *arg0)
{
    s32 var_v0;

    var_v0 = 0;
    if (arg0 != NULL) {
        var_v0 = arg0->unknown_2C;
    }
    return var_v0;
}
