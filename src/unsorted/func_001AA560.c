#include "m2c_prelude.h"

#pragma auto_inline on
#pragma inline_depth(4)
#include "m2c_prelude.h"
typedef struct Node { u8 unknown_00[8]; s32 flags; u8 unknown_0C[2]; s16 count; u8 unknown_10[0x30]; struct Node *children[1]; } Node;
extern s32 func_001AAAB0(Node *, void *);
s32 func_001AA560(Node *node, void *context, s32 flags)
{
    s32 i;
    if (!func_001AAAB0(node, context))
        return flags;
    flags |= node->flags;
    for (i = 0; i < node->count; i++)
        flags = func_001AA560(node->children[i], context, flags);
    return flags;
}
