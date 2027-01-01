#include "common.h"

typedef struct Node {
    struct Node *next;
} Node;

typedef struct Object {
    u8 pad_00[0x14];
    Node *unknown_14;
} Object;

s32 func_00170498(Object *arg0)
{
    s32 count = 0;
    Node *node;

    for (node = arg0->unknown_14; node != NULL; node = node->next)
        count++;
    return count;
}
