#include "common.h"

typedef struct Entry {
    s32 unknown_00;
    u32 start;
    u32 size;
} Entry;

typedef struct Queue {
    Entry *entries;
    s32 capacity;
    s32 count;
    s32 unknown_0C;
    s32 first;
} Queue;

s32 func_0019CEC8(Queue *arg0, u32 arg1, u32 arg2, u32 arg3)
{
    u32 limit = arg2 + arg3;
    s32 count = arg0->count;
    s32 capacity = arg0->capacity;
    s32 index = arg0->first;
    s32 i;

    for (i = 0; i < arg0->count; i++) {
        Entry *entry = &arg0->entries[index];
        u32 start = entry->start;
        u32 end = start + entry->size;
        if (end <= limit) {
            if (arg1 >= start && arg1 < end)
                return i;
        } else if ((arg1 >= start && arg1 < limit) || (arg1 >= arg2 && arg1 < end - arg3)) {
            return i;
        }
        index = index + 1 < capacity ? index + 1 : index - capacity + 1;
    }
    return -1;
}
