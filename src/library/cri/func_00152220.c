#include "common.h"

typedef struct Object {
    u8 pad_00[0x98];
    s16 unknown_98;
    u8 pad_9A[0x2];
    s16 unknown_9C;
} Object;

s32 func_00152220(Object *arg0)
{
    if (arg0->unknown_98 == 0)
        return 0x10;
    if (arg0->unknown_98 == 2) {
        if (arg0->unknown_9C == 2)
            return 4;
        if (arg0->unknown_9C == 1)
            return 8;
        return 0x10;
    }
    if (arg0->unknown_98 == 1) {
        if (arg0->unknown_9C == 2)
            return 4;
        return 0x10;
    }
    return 0x10;
}
