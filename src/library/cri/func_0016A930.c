#include "common.h"

typedef struct Range {
    s32 start;
    s32 size;
} Range;

extern Range D_003CA500;

void func_0016A840(Range *, s32, s32, s32);

void func_0016A930(s32 arg0, Range *arg1)
{
    arg1->start = 0;
    arg1->size = 0;
    if (D_003CA500.start != 0)
        func_0016A840(arg1, arg0, D_003CA500.start, D_003CA500.size);
}
