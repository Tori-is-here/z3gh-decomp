#include "common.h"

typedef struct Object {
    u8 pad_00[0x18];
    s32 unknown_18;
    s32 unknown_1C;
} Object;

s32 func_0015E928(Object *arg0, s32 arg1, s32 arg2)
{
    arg0->unknown_1C = arg1;
    arg0->unknown_18 = arg2;
    return 1;
}
