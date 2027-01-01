#include "common.h"

typedef struct Object {
    u8 pad_00[0x8];
    u64 unknown_08;
    u8 pad_10[0x18];
    s32 unknown_28;
} Object;

s32 func_00169DB8(Object *arg0)
{
    u64 size = (s64)arg0->unknown_28 << 11;

    if (arg0->unknown_08 < size)
        size = arg0->unknown_08;
    return size & 0xFFFFFFFF;
}
