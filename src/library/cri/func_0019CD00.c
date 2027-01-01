#include "common.h"

typedef struct Entry {
    s32 words[3];
} Entry;

typedef struct Queue {
    Entry *entries;
    s32 capacity;
    s32 count;
    s32 tail;
} Queue;

s32 func_0019CD00(Queue *arg0, Entry *arg1, s32 *arg2)
{
    s32 index;

    if (arg0->count == arg0->capacity) {
        *arg2 = 1;
        return -1;
    }
    index = arg0->tail;
    arg0->entries[index] = *arg1;
    arg0->tail = index + 1 >= arg0->capacity ? index + 1 - arg0->capacity : index + 1;
    arg0->count++;
    if (arg0->count >= arg0->capacity)
        *arg2 = 1;
    else
        *arg2 = 0;
    return 0;
}
