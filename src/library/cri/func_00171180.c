#include "common.h"

typedef struct Entry {
    s8 used;
    u8 pad_01[3];
    s32 unknown_04;
    s32 unknown_08;
    s32 unknown_0C;
    s32 handle;
} Entry;

extern Entry D_003D8F98[];
extern const char D_0041C440[];

void *memset(void *, s32, u32);
s32 func_00167438(s32, s32 *, s32, s32 *, s32);
void format_deci2_debug_output(const char *, ...);

Entry *func_00171180(s32 arg0, s32 arg1, s32 arg2)
{
    s32 words[4];
    s32 i;
    Entry *entry;

    for (i = 0; i < 32; i++) {
        entry = &D_003D8F98[i];
        if (entry->used == 0)
            break;
    }
    if (i == 32)
        return NULL;
    memset(entry, 0, sizeof(Entry));
    entry->unknown_04 = arg0;
    entry->unknown_0C = arg2;
    entry->unknown_08 = arg1;
    words[0] = arg0;
    words[1] = arg1;
    words[2] = arg2;
    words[3] = (s32)entry;
    entry->handle = func_00167438(0, words, 4, words, 1);
    if (entry->handle == 0) {
        format_deci2_debug_output(D_0041C440);
        return NULL;
    }
    entry->used = 1;
    return entry;
}
