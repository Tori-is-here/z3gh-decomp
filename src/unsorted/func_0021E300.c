#include "m2c_prelude.h"

#pragma inline_depth(2)
#pragma auto_inline on
typedef struct Node { u8 unknown_00[0x28]; struct Node *left, *right; u8 *object; } Node;
void func_0021E550(void *dst, void *a, void *b)
{
    asm volatile {
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        vadd.xyz vf1, vf1, vf2
        sqc2 vf1, 0(dst)
    }
}
void func_0021E530(u8 *object, void *offset)
{
    func_0021E550(object + 0x20, object + 0x20, offset);
}
void func_0021E300(Node *node, void *offset, s32 flags)
{
    func_0021E530(node->object, offset);
    if ((flags & 2) && node->left)
        func_0021E300(node->left, offset, flags);
    if ((flags & 1) && node->right)
        func_0021E300(node->right, offset, flags);
}
