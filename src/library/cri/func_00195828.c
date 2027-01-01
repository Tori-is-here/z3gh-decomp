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

void func_001958E8(void *, s32);
s32 func_0017F170(const u8 *);

void func_00195828(void *arg0, Stream *arg1)
{
    Block block;

    while (arg1->methods->unknown_18(arg1, 1, 4, &block),
           block.size == 4 && func_0017F170(block.data) == 0x80) {
        arg1->methods->unknown_20(arg1, 0, &block);
        func_001958E8(arg0, 4);
    }
    arg1->methods->unknown_1C(arg1, 1, &block);
}
