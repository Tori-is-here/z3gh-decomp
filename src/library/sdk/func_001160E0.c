#include "common.h"

typedef struct Node {
    struct Node *next;
    volatile s32 timer;
    s32 callback;
    s32 argument;
} Node;

extern Node *D_00430380;

s32 func_00115548(void);
void func_00115F50(void);
s32 func_00115BE0(s32, s64, void (*)(void), Node *);
s32 func_001157A0(s32);

static __inline__ Node *take_node(void)
{
    Node *node = D_00430380;

    if (node != NULL)
        D_00430380 = node->next;
    return node;
}

static __inline__ void free_node(Node *node)
{
    node->next = D_00430380;
    D_00430380 = node;
    node->timer = 0;
}

s32 func_001160E0(s64 arg0, s32 arg1, s32 arg2)
{
    Node *node;
    s32 timer;
    if (arg1 == 0)
        return 0x80000016;
    node = take_node();
    if (node == NULL)
        return 0x80008005;
    timer = func_00115548();
    if (timer < 0) {
        node->next = D_00430380;
        D_00430380 = node;
        node->timer = 0;
        return timer;
    }
    node->callback = arg1;
    node->argument = arg2;
    node->timer = timer;
    func_00115BE0(timer, arg0, func_00115F50, node);
    func_001157A0(timer);
    return ((s32)node << 4) | (timer & 0xFE) | 1;
}
