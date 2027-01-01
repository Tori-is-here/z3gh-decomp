#include "common.h"

typedef struct Entry {
    s8 unknown_00;
    u8 pad_01[0x17];
} Entry;

extern s32 D_003D08D0;
extern Entry D_003D0920[];

Entry *func_0016D4F8(void)
{
    s32 i;
    Entry *entry = NULL;

    for (i = 0; i < D_003D08D0; i++) {
        entry = &D_003D0920[i];
        if (entry->unknown_00 == 0)
            break;
    }
    if (i == D_003D08D0)
        return NULL;
    entry->unknown_00 = 1;
    return entry;
}
