#include "common.h"

typedef struct Entry {
    void *table;
    s32 used;
    const char *name;
    s32 unknown_0C;
    s32 unknown_10;
    s32 unknown_14;
    s32 unknown_18;
    void (*callback)(void *);
    struct Entry *self;
} Entry;

extern Entry D_003D3C80[];
extern u8 D_003D3C48[];
extern const char D_0041C328[];

void func_0016EFA0(void *);
void func_0016F178(Entry *);

Entry *func_0016F060(s32 arg0, s32 arg1)
{
    s32 i;
    Entry *entry;

    for (i = 0; i < 32; i++) {
        if (D_003D3C80[i].used == 0)
            break;
    }
    if (i == 32)
        return NULL;
    entry = &D_003D3C80[i];
    entry->used = 1;
    entry->table = D_003D3C48;
    entry->unknown_14 = arg0;
    entry->unknown_18 = arg1;
    entry->name = D_0041C328;
    entry->callback = func_0016EFA0;
    entry->self = entry;
    func_0016F178(entry);
    return entry;
}
