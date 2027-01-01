#include "common.h"

typedef struct Node {
    struct Node *next;
    s32 unknown_04;
    void *unknown_08;
    s32 unknown_0C;
} Node;

typedef struct Object {
    u8 pad_00[0xC];
    Node *nodes;
    s32 count;
    Node *free;
    Node *lists[4];
} Object;

void func_0016FEE8(Object *arg0)
{
    s32 i;
    Node *nodes = arg0->nodes;

    arg0->free = nodes;
    for (i = 0; i < arg0->count - 1; i++) {
        nodes[i].next = &nodes[i + 1];
        nodes[i].unknown_08 = 0;
        nodes[i].unknown_0C = 0;
    }
    nodes[i].next = 0;
    nodes[i].unknown_08 = 0;
    nodes[i].unknown_0C = 0;
    for (i = 0; i < 4; i++)
        arg0->lists[i] = 0;
}
