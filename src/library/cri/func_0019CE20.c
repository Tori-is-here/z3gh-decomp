#include "common.h"

typedef struct Entry {
    s32 words[3];
} Entry;

typedef struct Queue {
    Entry *entries;
    s32 capacity;
    s32 count;
    s32 tail;
    s32 head;
} Queue;

s32 func_0019CEC8(Queue *, s32, s32, s32);

void func_0019CE20(Queue *arg0, s32 arg1, Entry *arg2, s32 arg3, s32 arg4)
{
    s32 count;
    s32 index;

    if (arg0->count == 0)
        return;
    count = func_0019CEC8(arg0, arg1, arg3, arg4);
    if (count == -1)
        return;
    index = arg0->head + count;
    index = index >= arg0->capacity ? index - arg0->capacity : index;
    arg0->count -= count;
    arg0->head = index;
    *arg2 = arg0->entries[index];
}
