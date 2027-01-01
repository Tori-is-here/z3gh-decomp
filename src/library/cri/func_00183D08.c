#include "common.h"

typedef struct Range {
    s32 unknown_00;
    s32 unknown_04;
    s32 unknown_08;
} Range;

typedef struct Object {
    u8 pad_00[0x1C];
    s32 unknown_1C;
    u8 pad_20[0x144];
    Range unknown_164;
    Range unknown_170;
    Range *unknown_17C;
} Object;

s32 func_0018B740(const char *, ...);
s32 func_00183C20(Object *);

extern const char D_0041CCA0[];

s32 func_00183D08(Object *arg0, s32 arg1, s32 arg2, s32 arg3)
{
    Range *range = &arg0->unknown_170;
    Range *other = &arg0->unknown_164;

    if (arg1 == 0) {
        range->unknown_00 = 0;
        range->unknown_04 = 0;
        range->unknown_08 = 0;
        arg0->unknown_17C = other;
    } else {
        if (arg2 < (arg0->unknown_1C + 4) * arg3)
            return func_0018B740(D_0041CCA0);
        range->unknown_00 = arg1;
        range->unknown_04 = arg2;
        range->unknown_08 = arg3;
        arg0->unknown_17C = range;
    }
    return func_00183C20(arg0);
}
