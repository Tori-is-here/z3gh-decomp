#include "common.h"

typedef struct Object {
    u8 pad_00[0x4];
    s32 unknown_04;
    s32 unknown_08;
    s32 unknown_0C;
} Object;

s32 func_00184808(Object *arg0)
{
    s32 result = 0;

    if (arg0->unknown_04 == 0) {
        if (arg0->unknown_08 != 0 && arg0->unknown_0C == 0)
            result = 2;
    } else if (arg0->unknown_0C == 0)
        result = 3;
    else
        result = 1;
    return result;
}
