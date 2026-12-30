#include "m2c_prelude.h"

extern u8 *g_mode_reset_word_00428454;
int strcmp_00128290(const char *, const char *);

typedef struct PoolEntry {
    u8 header[12];
    s32 value;
    u8 payload[48];
    const char *name;
    u8 tail[12];
} PoolEntry;

static inline PoolEntry *find_entry(u8 *pool, const char *name)
{
    s32 i;
    PoolEntry *entry = (PoolEntry *)(pool + 0x430);
    for (i = 0; i < 72; ++i, ++entry) {
        if (entry->name != NULL && strcmp_00128290(entry->name, name) == 0)
            return entry;
    }
    return NULL;
}

s32 func_00296E40(const char *name, s32 value)
{
    PoolEntry *entry = find_entry(g_mode_reset_word_00428454, name);
    if (entry == NULL)
        return -1;
    entry->value = value;
    return ((u32)entry - (u32)(g_mode_reset_word_00428454 + 0x430)) / sizeof(*entry);
}
