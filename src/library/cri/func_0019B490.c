#include "common.h"

typedef struct Object {
    u8 pad_00[0x48];
    s32 unknown_48;
    s32 unknown_4C;
} Object;

s32 func_0019B5A8(Object *);
void func_0019C4C8(Object *);

s32 func_0019B490(Object *arg0)
{
    s32 result = arg0->unknown_48;

    switch (arg0->unknown_4C) {
    case 2:
        result = 2;
        break;
    case 3:
        result = 3;
        break;
    case 4:
    case 6:
        if (func_0019B5A8(arg0) != 0) {
            func_0019C4C8(arg0);
            result = 4;
        }
        break;
    }
    return result;
}
