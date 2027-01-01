#include "common.h"

typedef struct Words {
    s32 value[3];
} Words;

typedef struct Object {
    u8 pad_00[0x14];
    Words unknown_14;
} Object;

s32 func_0017EF68(void *);
s32 func_0017ED98(s32, u32);

s32 func_0017E988(Object *arg0, Words *arg1)
{
    s32 result = func_0017EF68(arg0);

    if (result != 0)
        return func_0017ED98(0, 0xFF020201);
    *arg1 = arg0->unknown_14;
    return result;
}
