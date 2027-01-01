#include "common.h"

typedef struct Entry {
    s8 unknown_00;
    u8 pad_01[0xB];
} Entry;

extern Entry D_003C6048[];

Entry *func_0015BBD8(void)
{
    s32 i;
    Entry *entry;

    for (i = 0; i < 16; i++) {
        entry = &D_003C6048[i];
        if (entry->unknown_00 == 0)
            break;
    }
    if (i < 16)
        return entry;
    return NULL;
}
