#include "common.h"

typedef struct Tag {
    s64 words[2];
} Tag;

typedef struct Entry {
    s64 first;
    s64 second;
    s32 unknown_10;
    s32 unknown_14;
} Entry;

typedef struct Object {
    u8 *data;
    Tag *tags;
    s32 count;
    s32 unknown_0C;
    s32 unknown_10;
    s32 unknown_14;
    u8 unknown_18[0x2C];
    s32 unknown_44;
    u8 unknown_48[8];
    Entry *entries;
    s32 entry_count;
    s32 unknown_58;
    s32 unknown_5C;
} Object;

#define PHYSICAL(address) ((address) & 0xFFFFFFF)
#define D4_MADR (*(volatile u32 *)0x1000B410)
#define D4_QWC (*(volatile u32 *)0x1000B420)
#define D4_TADR (*(volatile u32 *)0x1000B430)

void func_00199450(Tag *, u32, s32, s32);
void setD4_CHCR(u32);

s32 func_001994F0(Object *arg0)
{
    s32 i;

    arg0->unknown_44 = 1;
    arg0->unknown_0C = 0;
    arg0->unknown_10 = 0;
    arg0->unknown_14 = 0;
    arg0->unknown_58 = 0;
    arg0->unknown_5C = 0;
    for (i = 0; i < arg0->entry_count; i++) {
        arg0->entries[i].unknown_10 = 0;
        arg0->entries[i].unknown_14 = 0;
        arg0->entries[i].first = -1;
        arg0->entries[i].second = -1;
    }
    for (i = 0; i < arg0->count; i++)
        func_00199450(arg0->tags + i, PHYSICAL(i * 2048 + (u32)arg0->data), 3, 128);
    func_00199450(arg0->tags + i, PHYSICAL((u32)arg0->tags), 2, 0);
    D4_QWC = 0;
    D4_MADR = PHYSICAL((u32)arg0->data);
    D4_TADR = PHYSICAL((u32)arg0->tags);
    setD4_CHCR(5);
    return 1;
}
