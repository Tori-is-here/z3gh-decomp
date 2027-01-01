#include "common.h"

typedef struct Node {
    struct Node *next;
    s32 unknown_04;
    s32 unknown_08;
    s32 size;
} Node;

typedef struct Object {
    u8 pad_00[0x18];
    Node *lists[4];
    s32 (*unknown_28)(s32, s32);
    s32 unknown_2C;
} Object;

s32 func_0016FF78(Object *arg0, u32 arg1)
{
    s32 total;
    Node *node;

    if (arg1 >= 4) {
        if (arg0->unknown_28 != NULL)
            arg0->unknown_28(arg0->unknown_2C, -3);
        return 0;
    }
    total = 0;
    for (node = arg0->lists[arg1]; node != NULL; node = node->next)
        total += node->size;
    return total;
}
