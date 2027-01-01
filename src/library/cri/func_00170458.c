#include "common.h"

typedef struct Node {
    struct Node *next;
} Node;

typedef struct Object {
    u8 pad_00[0x18];
    Node *lists[1];
} Object;

s32 func_00170458(Object *arg0, s32 arg1)
{
    s32 count = 0;
    Node *node;

    for (node = arg0->lists[arg1]; node != NULL; node = node->next)
        count++;
    return count;
}
