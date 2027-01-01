#include "common.h"

typedef struct Words {
    s32 value[5];
} Words;

typedef struct Object {
    u8 pad_00[0x250];
    Words unknown_250;
} Object;

s32 func_001828E0(Object *);
s32 func_00180030(s32, u32);

s32 func_0017FFB0(Object *arg0, Words *arg1)
{
    s32 result = func_001828E0(arg0);

    if (result != 0)
        return func_00180030(0, 0xFF030204);
    *arg1 = arg0->unknown_250;
    return result;
}
