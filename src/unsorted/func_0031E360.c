#include "m2c_prelude.h"

typedef struct Node { u8 pad[0xE]; s16 count; u8 pad2[0x30]; struct Node *children[1]; } Node;
s32 func_0031E360(Node *node, void *context, s32 total)
{
    s32 i;
    while (1) {
        if (node->count > 1) {
            for (i = 0; i < node->count; i++)
                total = func_0031E360(node->children[i], context, total);
            return total;
        }
        if (node->count != 1)
            return total + 1;
        node = node->children[0];
    }
}
