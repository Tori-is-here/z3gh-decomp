#include "common.h"

typedef struct Chunk {
    s32 data;
    s32 size;
} Chunk;

typedef struct Node {
    struct Node *next;
    s32 unknown_04;
    Chunk chunk;
} Node;

typedef struct Pool {
    s32 unknown_00;
    u8 unknown_04;
    s8 mode;
    u8 pad_06[14];
    Node *free;
    Node *lists[4];
    void (*error)(void *, s32);
    void *argument;
} Pool;

void func_0016EF58(void);
void func_001704D0(Chunk *, s32, Chunk *, Chunk *);
void func_0016EF70(void);

void func_00170128(Pool *arg0, u32 arg1, Chunk *arg2)
{
    Node *node;
    Node *next;
    Node **link;

    if (arg1 >= 4) {
        if (arg0->error != NULL)
            arg0->error(arg0->argument, -3);
        return;
    }
    if (arg2->size <= 0 || arg2->data == 0)
        return;
    func_0016EF58();
    node = NULL;
    link = &arg0->lists[arg1];
    for (next = *link; next != NULL; next = node->next) {
        node = next;
        link = &node->next;
    }
    if (arg0->mode == 1 && node != NULL && node->chunk.data + node->chunk.size == arg2->data) {
        node->chunk.size += arg2->size;
    } else {
        node = arg0->free;
        if (node == NULL) {
            if (arg0->error != NULL)
                arg0->error(arg0->argument, -3);
        } else {
            arg0->free = node->next;
            node->chunk = *arg2;
            node->next = NULL;
            *link = node;
        }
    }
    func_0016EF70();
}
