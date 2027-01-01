#include "common.h"

typedef struct Range {
    s32 start;
    s32 size;
} Range;

static __inline__ s32 get_size(Range *range) { return range->size; }

void func_001704D0(Range *arg0, s32 arg1, Range *arg2, Range *arg3)
{
    *arg2 = *arg0;
    arg3->size = arg2->size;
    if (arg2->size > arg1)
        arg2->size = arg1;
    arg3->size -= arg2->size;
    if (!arg3->size)
        arg3->start = 0;
    else
        arg3->start = arg2->start + get_size(arg2);
}
