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

void func_0016FFF0(Pool *arg0, u32 arg1, s32 arg2, Chunk *arg3)
{
    Chunk chunk;
    Chunk rest;
    Node *node;

    if (arg1 >= 4) {
        if (arg0->error != NULL)
            arg0->error(arg0->argument, -3);
        arg3->data = 0;
        arg3->size = 0;
        return;
    }
    func_0016EF58();
    node = arg0->lists[arg1];
    if (node != NULL) {
        chunk = node->chunk;
        if (arg2 >= chunk.size) {
            *arg3 = chunk;
            arg0->lists[arg1] = node->next;
            node->next = arg0->free;
            arg0->free = node;
        } else if (arg0->mode == 1) {
            func_001704D0(&chunk, arg2, &chunk, &rest);
            *arg3 = chunk;
            node->chunk = rest;
        } else {
            arg3->data = 0;
            arg3->size = 0;
        }
    } else {
        arg3->data = 0;
        arg3->size = 0;
    }
    func_0016EF70();
}
