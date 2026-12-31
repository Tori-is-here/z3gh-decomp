#include "m2c_prelude.h"

typedef struct Node {
    u8 unknown_00[0x24];
    struct Node *child;
    struct Node *next;
    u8 *data;
} Node;

void func_0020C640(Node *, u8 *);

static inline void relocate(Node *node, u8 *base)
{
    if (node->child != 0) {
        node->child = (Node *)(base + (u32)node->child);
        func_0020C640(node->child, base);
    }
    if (node->next != 0) {
        node->next = (Node *)(base + (u32)node->next);
        func_0020C640(node->next, base);
    }
    if (node->data != 0)
        node->data = base + (u32)node->data;
}

void func_0020C640(Node *node, u8 *base)
{
    if (node->child != 0) {
        node->child = (Node *)(base + (u32)node->child);
        relocate(node->child, base);
    }
    if (node->next != 0) {
        node->next = (Node *)(base + (u32)node->next);
        relocate(node->next, base);
    }
    if (node->data != 0)
        node->data = base + (u32)node->data;
}
