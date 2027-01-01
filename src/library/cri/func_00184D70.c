#include "common.h"

typedef struct Object {
    u8 pad_00[0x1A4];
    s32 unknown_1A4;
} Object;

typedef struct Object2 {
    u8 pad_00[0x2C];
    s32 unknown_2C;
} Object2;

void func_00189A08(void *);

void func_00184D70(Object *arg0, Object2 *arg1)
{
    if (arg0->unknown_1A4 < arg1->unknown_2C) {
        func_00189A08(arg0);
    }
    arg0->unknown_1A4 = arg1->unknown_2C;
}
