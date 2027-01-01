#include "common.h"

typedef struct Entry {
    u8 pad_00[0x18];
    u8 unknown_18;
    u8 pad_19[0x27];
} Entry;
typedef struct Object {
    u8 pad_00[0x180];
    Entry entries[0x1A];
} Object;
Entry *func_001A2128(Object *arg0, s32 arg1)
{
    Entry *result = NULL;
    s32 i;
    for (i = 0; i < 0x1A; i++) {
        Entry *entry = &arg0->entries[i];
        if (entry->unknown_18 == arg1) {
            result = entry;
            break;
        }
    }
    return result;
}
