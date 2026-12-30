#include "m2c_prelude.h"
typedef struct Event { u8 unknown_00[8]; s32 flags; u16 buttons, unknown_0E; s16 number; u8 unknown_12[0xE]; s32 options; } Event;
typedef struct Entry { Event *parts[16]; u16 blocked, limited, marked, flags; s16 number; s8 marks[6]; } Entry;
typedef struct Table { s32 unknown_00, player; s32 count; Entry *entries; } Table;
extern u8 *g_render_data_base;
extern s32 func_001C87B0(s32, s16);
extern s32 func_001C8530(s32, Event *);
extern s32 func_001E27B0(void *);
static inline void block_entry(Entry *entry, s32 depth)
{
    entry->blocked |= 1 << depth;
    if (depth == 0)
        entry->flags |= 0x10;
}
void func_0031E6E0(Event *event, Table *table, Entry *entry, s32 depth)
{
    s32 result;
    if (event->options & 0x80)
        entry->marked |= 1 << depth;
    if (event->flags & 2) {
        result = func_001C87B0(table->player, event->number);
        if (result == 0)
            block_entry(entry, depth);
        if (result == 1) {
            entry->limited |= 1 << depth;
            if (func_001C8530(table->player, event) == 0)
                block_entry(entry, depth);
        }
        entry->number = event->number;
    } else {
        result = func_001C8530(table->player, event);
        if (result == 0) {
            if (!(event->flags & 0x800))
                block_entry(entry, depth);
        }
        if (result == 1) {
            entry->flags |= 0x20;
            entry->limited |= 1 << depth;
        }
    }
    if (event->buttons == 0x40)
        entry->flags |= 1;
    if (event->buttons == 0x4000 || (event->flags & 0x2000))
        entry->flags |= 0x40;
    if (event->buttons == 0x8000 || (event->flags & 0x400))
        entry->flags |= 0x10;
    if (event->flags & 4) {
        entry->flags |= 2;
        if (!func_001E27B0(g_render_data_base + table->player * 0x2030 + 0x830))
            entry->flags |= 0x10;
    }
}
