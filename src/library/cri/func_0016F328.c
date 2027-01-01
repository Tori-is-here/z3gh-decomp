#include "common.h"

typedef struct Block {
    void *data;
    s32 size;
} Block;

typedef struct Object {
    u8 pad_00[0xC];
    s32 unknown_0C;
    s32 unknown_10;
    s32 unknown_14;
    s32 unknown_18;
    void (*unknown_1C)(s32, s32);
    s32 unknown_20;
} Object;

void func_0016EF58(void);
void func_0016EF70(void);

void func_0016F328(Object *arg0, s32 arg1, Block *arg2)
{
    s32 left;
    s32 used;
    s32 limit;
    s32 start;
    void *data;

    if (arg2->size <= 0 || arg2->data == 0)
        return;
    func_0016EF58();
    switch (arg1) {
    case 1:
        left = arg0->unknown_10 - arg2->size;
        if (left < 0)
            left = 0;
        used = arg0->unknown_0C;
        limit = arg0->unknown_18;
        start = arg0->unknown_14;
        data = arg2->data;
        arg0->unknown_10 = left;
        used += arg2->size;
        if (used > limit)
            used = limit;
        arg0->unknown_0C = used;
        if (left == (s32)data - start)
            break;
    case 0:
        if (arg0->unknown_1C != 0)
            arg0->unknown_1C(arg0->unknown_20, -3);
        break;
    default:
        arg2->size = 0;
        arg2->data = 0;
        if (arg0->unknown_1C != 0)
            arg0->unknown_1C(arg0->unknown_20, -3);
        break;
    }
    func_0016EF70();
}
