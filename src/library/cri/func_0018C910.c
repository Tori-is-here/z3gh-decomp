#include "common.h"

typedef struct Object {
    u8 unknown_00;
    u8 unknown_01;
} Object;

s32 func_0018C910(Object *arg0, s32 arg1, s32 *arg2)
{
    s32 var_v0;

    *arg2 = 0x12;
    var_v0 = 0;
    if (arg1 < 0x12) {
        return var_v0;
    }
    if (arg0->unknown_00 != 0x80) {
        return var_v0;
    }
    var_v0 = arg0->unknown_01 == 1;
    return var_v0;
}
