#include "common.h"

typedef struct Node {
    struct Node *next;
    s32 unknown_04;
    volatile s32 unknown_08;
    volatile s32 unknown_0C;
    s32 unknown_10[2];
    s64 unknown_18;
    s32 unknown_20[2];
    void *unknown_28;
} Node;

typedef struct Pool {
    u8 unknown_00[0xC];
    volatile s32 unknown_0C;
    volatile s32 unknown_10;
    Node *free;
} Pool;

extern Pool D_003A46C8;

s32 func_00115548(void)
{
    Node *node = D_003A46C8.free;

    if (node == 0)
        return 0x80008005;
    D_003A46C8.unknown_10++;
    node->unknown_28 = 0;
    node->unknown_18 = 0;
    node->unknown_0C = 0;
    D_003A46C8.unknown_0C++;
    node->unknown_08 = ((D_003A46C8.unknown_0C << 1) & 0x3FE) | 1;
    D_003A46C8.free = node->next;
    return ((s32)node << 4) | node->unknown_08;
}
