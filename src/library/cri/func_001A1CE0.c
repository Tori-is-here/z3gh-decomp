#include "common.h"

typedef struct Entry {
    s32 words[4];
} Entry;

typedef struct Pool {
    s32 count;
    s32 used;
    Entry *entries;
} Pool;

extern Pool D_0044AA58;

s32 func_001A1E78(Entry *);
void func_001A1E10(Entry *, s32, s32);

Entry *func_001A1CE0(s32 arg0, s32 arg1)
{
    s32 i;
    Entry *entry = NULL;
    s32 count = D_0044AA58.count;
    s32 used = D_0044AA58.used;
    Entry *entries = D_0044AA58.entries;

    if (used >= count)
        return NULL;
    i = 0;
    while (i < count) {
        entry = &entries[i];
        i++;
        if (func_001A1E78(entry) != 0)
            break;
    }
    func_001A1E10(entry, arg0, arg1);
    D_0044AA58.used++;
    return entry;
}
