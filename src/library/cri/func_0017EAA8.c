#include "common.h"

typedef struct Block {
    s32 words[8];
} Block;

typedef struct Object {
    u8 pad_00[0x20];
    Block block;
} Object;

s32 func_0017EF68(Object *);
s32 func_0017ED98(void *, u32);

s32 func_0017EAA8(Object *arg0, Block *arg1)
{
    if (func_0017EF68(arg0) != 0)
        return func_0017ED98(NULL, 0xFF020202);
    *arg1 = arg0->block;
    return 0;
}
