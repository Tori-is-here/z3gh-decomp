#include "common.h"

typedef struct Object {
    u8 pad_00[0x2C];
    s32 unknown_2C;
} Object;

s32 func_0015E938(Object *arg0, s32 arg1)
{
    arg0->unknown_2C = arg1;
    return 1;
}
