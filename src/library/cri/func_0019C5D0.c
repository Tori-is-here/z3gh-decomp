#include "common.h"

typedef struct Object {
    u8 pad_00[0x48];
    s32 unknown_48;
    s32 unknown_4C;
} Object;

s32 func_001A07E0(s32, s32, s32, s32, s32);

s32 func_0019C5D0(Object *arg0)
{
    s32 var_v0;

    if (!((arg0->unknown_48 != 4) || (var_v0 = func_001A07E0(arg0, 7, 7, 0, 0), (var_v0 == 0)))) {
        return var_v0;
    }
    arg0->unknown_48 = 1;
    var_v0 = 0;
    arg0->unknown_4C = 1;
    return var_v0;
}
