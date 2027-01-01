#include "common.h"

typedef struct Inner {
    s32 unknown_00;
    s32 unknown_04;
    s32 unknown_08;
} Inner;

typedef struct Object {
    u8 pad_00[0x1A8];
    Inner inner;
} Object;

typedef struct Range {
    s32 start;
    s32 size;
} Range;

s32 func_00187660(Object *);
void func_00187758(Range *, s32, Range *);

void func_00187BD0(Object *arg0, s32 arg1, s32 *arg2, s32 *arg3)
{
    Inner *inner = &arg0->inner;
    Range range;
    Range result;

    *arg3 = 0;
    *arg2 = 0;
    if (func_00187660(arg0) == 1) {
        s32 start = inner->unknown_04;
        s32 size = inner->unknown_08;
        range.size = size;
        range.start = start;
        func_00187758(&range, arg1, &result);
    }
}
