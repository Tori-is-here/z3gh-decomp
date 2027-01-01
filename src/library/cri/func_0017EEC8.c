#include "common.h"

typedef struct Block {
    s32 words[3];
} Block;

typedef struct Object {
    s32 unknown_00;
    Block unknown_04;
} Object;

extern Block *D_003DCC38;

s32 func_0017EF68(Object *);
s32 func_0017ED98(void *, u32);

s32 func_0017EEC8(Object *arg0, Block *arg1)
{
    if (arg0 == NULL) {
        *arg1 = *D_003DCC38;
    } else {
        if (func_0017EF68(arg0) != 0)
            return func_0017ED98(NULL, 0xFF020102);
        *arg1 = arg0->unknown_04;
    }
    return 0;
}
