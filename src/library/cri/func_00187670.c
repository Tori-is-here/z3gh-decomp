#include "common.h"

typedef struct Range {
    s32 start;
    s32 size;
} Range;

s32 func_00170710(Range *, s32, s32, Range *);

void func_00187670(Range *arg0, s32 arg1, s32 arg2, Range *arg3)
{
    Range range;
    Range result;

    if (arg0->start == 0) {
        arg3->start = 0;
        arg3->size = 0;
        return;
    }
    range.start = arg0->start;
    range.size = arg0->size;
    func_00170710(&range, arg1, arg2, &result);
    arg3->start = result.start;
    arg3->size = result.size;
}
