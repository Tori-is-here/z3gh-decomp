#include "common.h"

typedef struct Entry {
    s32 unknown_00;
    s32 unknown_04;
    s32 unknown_08;
} Entry;

typedef struct Object {
    u8 pad_00[0x3E8];
    Entry unknown_3E8;
} Object;

void func_001805D0(Object *arg0, s32 *arg1, s32 *arg2)
{
    Entry *entry = &arg0->unknown_3E8;

    if (arg1 != NULL)
        *arg1 = entry->unknown_00;
    if (arg2 != NULL)
        *arg2 = entry->unknown_08;
}
