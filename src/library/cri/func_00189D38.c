#include "common.h"

typedef struct Entry {
    s32 unknown_00;
    s32 unknown_04;
    s32 unknown_08;
} Entry;

typedef struct Object {
    u8 pad_00[0x1A8];
    Entry entry;
} Object;

void func_00189D38(Object *arg0, s32 *arg1, s32 *arg2)
{
    Entry *entry = &arg0->entry;
    s32 a = entry->unknown_04;

    *arg2 = entry->unknown_08;
    *arg1 = a;
}
