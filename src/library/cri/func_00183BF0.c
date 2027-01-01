#include "common.h"

typedef struct Entry {
    s32 unknown_00;
    void *unknown_04;
    s32 unknown_08;
} Entry;

typedef struct Object {
    u8 pad_00[0x164];
    Entry unknown_164;
    u8 pad_170[0xC];
    Entry *unknown_17C;
    s32 unknown_180;
    s32 unknown_184;
    s32 unknown_188;
    s32 unknown_18C;
} Object;

void func_00183BF0(Object *arg0, s32 arg1, s32 arg2, s32 arg3)
{
    Entry *entry = &arg0->unknown_164;

    arg0->unknown_184 = arg3;
    arg0->unknown_18C = 0;
    arg0->unknown_180 = arg1;
    arg0->unknown_188 = 0;
    arg0->unknown_17C = entry;
    entry->unknown_04 = (void *)(arg2 - arg3);
    entry->unknown_00 = arg1 + arg3;
    entry->unknown_08 = arg3;
}
