#include "common.h"

typedef struct Object {
    u8 pad_00[0x40];
    s32 unknown_40;
    u8 pad_44[0x14C];
    s32 unknown_190;
} Object;

s32 func_00189838(void *);
s32 func_001A1500(s32, s32, s32, s32);

s32 func_00189900(Object *arg0)
{
    s32 temp_v1;
    s32 var_v0;

    if (func_00189838(arg0) == 1) {
        return 0;
    } else {
        temp_v1 = arg0->unknown_190;
    }
    var_v0 = 0;
    if (temp_v1 == 0) {
        return var_v0;
    }
    var_v0 = (func_001A1500(arg0->unknown_40, 2, temp_v1, 0) == 0) ? 0 : -1;
    return var_v0;
}
