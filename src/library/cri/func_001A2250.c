#include "common.h"

typedef struct Block {
    s32 words[8];
} Block;

typedef struct Source {
    u8 pad_00[0x60];
    Block block;
} Source;

typedef struct Object {
    s32 unknown_00;
    Source *unknown_04;
} Object;

s32 func_001A1ED0(Object *);
void *memset(void *, s32, u32);

s32 func_001A2250(Object *arg0, Block *arg1)
{
    Block *block = &arg0->unknown_04->block;

    if (func_001A1ED0(arg0) == 0)
        return 0;
    memset(arg1, 0, 33);
    *arg1 = *block;
    return 1;
}
