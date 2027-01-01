#include "common.h"

typedef struct Range {
    s32 start;
    s32 size;
} Range;

typedef struct Part {
    volatile s32 kind;
    Range range;
} Part;

typedef struct Object {
    u8 pad_00[0x28];
    Part part;
} Object;

s32 func_00170710(Range *, s32, s32, Range *);

void func_001A4DC8(Object *arg0, s32 arg1, s32 arg2, s32 *arg3, s32 *arg4)
{
    Part *part = &arg0->part;
    s32 start;
    s32 size;
    Range range;
    Range result;

    if (part->kind != 1) {
        *arg3 = 0;
        *arg4 = 0;
        return;
    }
    start = part->range.start;
    if (start == 0) {
        *arg3 = 0;
        *arg4 = 0;
        return;
    }
    size = part->range.size;
    range.start = start;
    range.size = size;
    func_00170710(&range, arg1, arg2, &result);
    do {
        *arg3 = result.start;
        *arg4 = result.size;
    } while (0);
}
