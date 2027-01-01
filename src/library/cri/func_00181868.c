#include "common.h"

typedef struct Stream {
    struct Methods *methods;
} Stream;

typedef struct Block {
    u8 *data;
    s32 size;
} Block;

typedef struct Methods {
    u8 pad_00[0x18];
    void (*unknown_18)(Stream *, s32, s32, Block *);
    void (*unknown_1C)(Stream *, s32, Block *);
    void (*unknown_20)(Stream *, s32, Block *);
    s32 (*unknown_24)(Stream *, s32);
} Methods;

typedef struct Object {
    u8 pad_00[0x388];
    Block unknown_388;
} Object;

void func_001704D0(Block *, s32, Block *, Block *);
s32 func_00181D90(Stream *);

s32 func_00181868(Object *arg0, Stream *arg1)
{
    Block *block = &arg0->unknown_388;
    Block rest;
    u32 address;
    s32 aligned;

    arg1->methods->unknown_18(arg1, 1, 0x7FFFFFFF, block);
    {
        s32 start = (s32)block->data;
        s32 base = start & ~3;
        s32 bits = (start - base) * 8;
        s32 end = base + (bits >> 3) + 4;
        func_001704D0(block, end - start, block, &rest);
    }
    arg1->methods->unknown_20(arg1, 0, block);
    arg1->methods->unknown_1C(arg1, 1, &rest);
    func_00181D90(arg1);
    return 0;
}
