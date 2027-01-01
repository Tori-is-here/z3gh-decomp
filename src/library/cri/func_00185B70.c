#include "common.h"

typedef struct Entry {
    s32 unknown_00;
    s32 unknown_04;
    s32 pad_08[3];
} Entry;

typedef struct Object {
    u8 pad_00[0xBC];
    s32 unknown_BC;
    Entry entries[8];
} Object;

s32 func_00185BD8(Object *, s32);

s32 func_00185B70(Object *arg0)
{
    s32 index = arg0->unknown_BC % 8;

    if (arg0->entries[index].unknown_04 == 0)
        return 0;
    return func_00185BD8(arg0, index);
}
