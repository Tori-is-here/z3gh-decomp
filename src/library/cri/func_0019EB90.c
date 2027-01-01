#include "common.h"

typedef struct Object {
    u8 pad_00[0x150];
    s32 unknown_150;
} Object;

s32 func_00182BC8(s32, s32, s32);

extern s32 D_003DEB28;
extern s32 D_003DEB2C;

s32 func_0019EB90(Object *arg0, s32 arg1)
{
    s32 result;

    if (arg0->unknown_150 < 0)
        return -1;
    result = func_00182BC8(arg0->unknown_150, arg1, 0x57E4);
    D_003DEB28 = arg0->unknown_150;
    D_003DEB2C = result;
    return result;
}
