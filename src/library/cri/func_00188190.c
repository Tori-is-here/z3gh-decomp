#include "common.h"

typedef struct Object {
    u8 pad_00[0x4];
    s32 unknown_04;
} Object;

s32 func_00188190(Object *arg0)
{
    s32 var_v0;

    var_v0 = 0;
    if (arg0 != NULL) {
        var_v0 = arg0->unknown_04;
    }
    return var_v0;
}
