#include "common.h"

typedef struct Range {
    u8 *start;
    s32 size;
} Range;

void func_00187728(Range *arg0, Range *arg1, Range *arg2)
{
    arg2->start = arg1->start + arg1->size;
    arg2->size = arg0->size - (arg1->start - arg0->start) - arg1->size;
}
