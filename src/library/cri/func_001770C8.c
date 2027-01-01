#include "common.h"

typedef struct Entry {
    s32 unknown_00;
    s32 unknown_04;
} Entry;

typedef struct Object {
    u8 pad_00[0x148];
    Entry unknown_148;
} Object;

void func_001770C8(Object *arg0, s32 arg1, s32 arg2)
{
    Entry *entry = &arg0->unknown_148;

    entry->unknown_00 = arg1;
    entry->unknown_04 = arg2;
}
