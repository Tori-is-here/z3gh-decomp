#include "common.h"

typedef struct Entry {
    void *table;
    s8 used;
    s8 unknown_05;
    const char *name;
    s32 unknown_0C;
    s32 unknown_10;
    u8 pad_14[0x14];
    void (*callback)(void *);
    struct Entry *self;
} Entry;

extern Entry D_003D81A0[];
extern u8 D_003D8168[];
extern const char D_0041C368[];

void func_0016FCF0(void *);
void func_0016FEE8(Entry *);

Entry *func_0016FDB0(s32 arg0, s32 arg1, s32 arg2)
{
    s32 i;
    Entry *entry;

    for (i = 0; i < 64; i++) {
        if (D_003D81A0[i].used == 0)
            break;
    }
    if (i == 64)
        return NULL;
    entry = &D_003D81A0[i];
    entry->used = 1;
    entry->table = D_003D8168;
    entry->unknown_05 = arg0;
    entry->name = D_0041C368;
    entry->unknown_0C = arg1;
    entry->unknown_10 = arg2 / 16;
    entry->callback = func_0016FCF0;
    entry->self = entry;
    func_0016FEE8(entry);
    return entry;
}
