#include "common.h"

typedef struct Object {
    u8 pad_00[0x48];
    s32 unknown_48;
    s32 unknown_4C;
} Object;

s32 func_0019BAF8(Object *);
s32 func_0019B610(Object *);

s32 func_0019B530(Object *arg0)
{
    s32 state;

    if (func_0019BAF8(arg0) != 0 || func_0019B610(arg0) != 0)
        return arg0->unknown_48;
    state = arg0->unknown_48;
    switch (arg0->unknown_4C) {
    case 2:
    case 3:
    case 4:
        break;
    case 6:
        state = 6;
        break;
    }
    return state;
}
