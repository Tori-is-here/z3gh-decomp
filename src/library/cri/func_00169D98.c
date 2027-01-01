#include "common.h"

typedef struct Object {
    u8 pad_00[0x8];
    u64 unknown_08;
    u8 pad_10[0x18];
    s32 unknown_28;
} Object;

s32 func_00169D98(Object *arg0)
{
    u64 temp_a1;

    temp_a1 = arg0->unknown_08;
    return ((temp_a1 < (s64)arg0->unknown_28 << 0xB) ? temp_a1 : (s64)arg0->unknown_28 << 0xB) >> 0x20;
}
