#include "common.h"

typedef struct Entry {
    s32 unknown_00;
    s32 unknown_04;
    s32 unknown_08;
} Entry;
typedef struct Object {
    u8 pad_00[0x118];
    Entry entries[1];
} Object;
void func_001770A0(Object *arg0, s32 index, s32 arg2, s32 arg3, s32 arg4)
{
    Entry *entry = &arg0->entries[index];
    entry->unknown_00 = arg2;
    entry->unknown_04 = arg3;
    entry->unknown_08 = arg4;
}
