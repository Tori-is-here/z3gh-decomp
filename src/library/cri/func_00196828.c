#include "common.h"

typedef struct Time {
    s32 words[8];
} Time;

typedef struct Mark {
    s32 valid;
    Time time;
    s32 start;
    s32 count;
} Mark;

typedef struct Object {
    u8 pad_000[0xCDC];
    Time time;
    Mark first;
    Mark latest;
    u8 pad_D54[0x2C];
    Mark current;
} Object;

void func_0019F518(Time *, s32 *, s32 *);

void func_00196828(Object *arg0)
{
    Time time;
    s32 start;
    s32 count;
    Mark *current = &arg0->current;
    Mark *latest = &arg0->latest;
    Mark *first = &arg0->first;

    time = arg0->time;
    func_0019F518(&time, &start, &count);
    current->time = time;
    current->start = start - first->start;
    current->valid = 1;
    current->count = count;
    if (current->start >= latest->start)
        *latest = *current;
}
