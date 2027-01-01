#include "common.h"

typedef struct Object {
    u8 pad_00[0x20];
    s32 unknown_20;
} Object;

s32 func_00189848(Object *arg0)
{
    s32 result;

    switch (arg0->unknown_20) {
    case 0:
    case 0x101:
        result = 1;
        break;
    default:
        result = 0;
        break;
    }
    return result;
}
