#include "common.h"

typedef struct Object {
    u8 pad_00[0x4C];
    s32 unknown_4C;
} Object;

s32 func_0019C4B8(Object *arg0)
{
    arg0->unknown_4C = 4;
    return 0;
}
