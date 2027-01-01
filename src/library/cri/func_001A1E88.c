#include "common.h"

typedef struct Object {
    u8 pad_00[0xC];
    s32 unknown_0C;
} Object;

s32 func_001A1ED0();

s32 func_001A1E88(Object *arg0)
{
    s32 temp_v0;
    s32 var_v0;

    var_v0 = func_001A1ED0();
    if ((var_v0 != 0) &&
        ((temp_v0 = arg0->unknown_0C, (temp_v0 == 0x6B)) || (var_v0 = 0, ((temp_v0 < 0x6E) == 0)))) {
        var_v0 = 1;
    }
    return var_v0;
}
