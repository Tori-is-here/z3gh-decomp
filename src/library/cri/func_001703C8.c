#include "common.h"

typedef struct Range {
    s32 start;
    s32 size;
} Range;

typedef struct Node {
    struct Node *next;
    s32 unknown_04;
    Range range;
} Node;

typedef struct Object {
    u8 pad_00[5];
    s8 unknown_05;
    u8 pad_06[0x12];
    Node *lists[4];
    void (*unknown_28)(s32, s32);
    s32 unknown_2C;
} Object;

s32 func_001703C8(Object *arg0, u32 arg1, s32 arg2, s32 *arg3)
{
    Range range;

    *arg3 = 0;
    if (arg1 >= 4) {
        if (arg0->unknown_28 != NULL)
            arg0->unknown_28(arg0->unknown_2C, -3);
        return 0;
    }
    if (arg0->lists[arg1] == NULL)
        return 0;
    range = arg0->lists[arg1]->range;
    *arg3 = range.size;
    if (arg0->unknown_05 == 1) {
        if (range.size < arg2)
            return 0;
        return 1;
    }
    return range.size == arg2;
}
