#include "common.h"

typedef struct Object {
    u8 pad_00[0x14];
    s32 unknown_14;
} Object;

s32 func_00168108(Object *arg0)
{
    return ((s64)arg0->unknown_14 << 0xB) >> 0x20;
    return 0;
}
