#include "common.h"

typedef struct Object {
    u8 pad_00[0x44];
    s32 unknown_44;
    s32 unknown_48;
} Object;

s32 func_001A4780(s32, s32, s32);

s32 func_001A3940(Object *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4)
{
    arg0->unknown_44 = arg3;
    arg0->unknown_48 = arg4;
    return func_001A4780(arg0, arg1, arg2);
}
