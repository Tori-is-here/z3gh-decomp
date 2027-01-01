#include "common.h"

typedef struct Node {
    u8 bytes[0x700];
} Node;

typedef struct Pool {
    u8 pad_00[0x40];
    s32 unknown_40;
    Node *unknown_44;
} Pool;

extern Pool D_00439490;

void *memset(void *, s32, u32);

void func_0017C4D0(s32 arg0, u32 arg1, u32 arg2)
{
    while (arg2 < arg0 * sizeof(Node) + 64)
        arg0--;
    arg1 = (arg1 + 63) & ~63;
    memset((void *)arg1, 0, arg0 * sizeof(Node));
    D_00439490.unknown_40 = arg0;
    D_00439490.unknown_44 = (Node *)arg1;
}
