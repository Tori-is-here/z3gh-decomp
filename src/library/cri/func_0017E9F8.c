#include "common.h"

typedef struct Block {
    s32 words[8];
} Block;

typedef struct Object {
    u8 pad_00[0x40];
    Block blocks[1];
} Object;

s32 func_0017EF68(Object *);
s32 func_0017ED98(void *, u32);

static __inline__ Block *get_block(Object *object, s32 index) { return &object->blocks[index]; }

s32 func_0017E9F8(Object *arg0, Block *arg1, s32 arg2)
{
    if (func_0017EF68(arg0) != 0)
        return func_0017ED98(NULL, 0xFF020202);
    *arg1 = arg0->blocks[arg2];
    return 0;
}
