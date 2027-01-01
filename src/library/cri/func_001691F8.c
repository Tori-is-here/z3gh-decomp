#include "common.h"

typedef struct Object {
    u8 pad_00[0x8];
    u64 unknown_08;
    u8 pad_10[0xC];
    s32 unknown_1C;
    u8 *unknown_20;
    s32 unknown_24;
} Object;

s32 memcmp(const void *, const void *, u32);
void *memset(void *, s32, u32);

void func_001691F8(Object *arg0)
{
    u64 end = ((s64)arg0->unknown_1C + arg0->unknown_24) << 11;

    if (arg0->unknown_08 < end) {
        s32 size = end - arg0->unknown_08;
        memset(arg0->unknown_20 + (arg0->unknown_24 << 11) - size, 0, size);
    }
}
