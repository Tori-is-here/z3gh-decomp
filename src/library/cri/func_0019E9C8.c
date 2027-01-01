#include "common.h"

typedef struct Object {
    u8 pad_00[0x4C];
    s32 unknown_4C;
} Object;

typedef struct Other {
    u8 pad_00[0x2C0];
    s32 unknown_2C0;
} Other;

s32 func_0019E9C8(volatile Object *arg0, volatile Other *arg1)
{
    if (arg1->unknown_2C0 == -1)
        return 0;
    return arg0->unknown_4C == 4;
}
