#include "common.h"

typedef struct Object {
    u8 pad_00[0x4];
    s32 unknown_04;
    u8 pad_08[0x4];
    s32 unknown_0C;
} Object;

typedef struct Object2 {
    u8 pad_00[0x4];
    s32 unknown_04;
} Object2;

s32 func_001A1E88(void *);

s32 func_001A2728(Object *arg0, s32 *arg1)
{
    s32 var_v0;
    Object2 *temp_s1;

    temp_s1 = arg0->unknown_04 + 0xB0;
    var_v0 = func_001A1E88(arg0);
    if (var_v0 == 0) {
        return var_v0;
    }
    var_v0 = 0;
    if (arg0->unknown_0C < 0x6E) {
        return var_v0;
    }
    var_v0 = 1;
    *arg1 = temp_s1->unknown_04;
    return var_v0;
}
