#include "m2c_prelude.h"
typedef struct Shape { s32 unknown_00; u32 flags; } Shape;
typedef struct Node {
    u8 unknown_00[0x28];
    struct Node *children;
    struct Node *next;
    Shape *shape;
} Node;
extern void func_0021E130(Node *, u32);
static inline void set_subtree_flags(Node *node, u32 flags)
{
    if (node->next)
        func_0021E130(node->next, flags);
    if (node->children)
        func_0021E130(node->children, flags);
    if (node->shape)
        node->shape->flags |= flags;
}
static inline void set_tree_flags(Node *node, u32 flags)
{
    if (node->next)
        set_subtree_flags(node->next, flags);
    if (node->children)
        set_subtree_flags(node->children, flags);
    if (node->shape)
        node->shape->flags |= flags;
}
void func_0021E130(Node *node, u32 flags)
{
    if (node->next)
        set_tree_flags(node->next, flags);
    if (node->children)
        set_tree_flags(node->children, flags);
    if (node->shape)
        node->shape->flags |= flags;
}
