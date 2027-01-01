#include "common.h"

typedef struct Object {
    u8 pad_00[0x48];
    s32 unknown_48;
    s32 unknown_4C;
} Object;

void func_0019C5B0(s32);
s32 func_0019C5D0(Object *);
s32 func_0019C630(Object *);

s32 func_0019C548(Object *arg0)
{
    s32 result;

    if (arg0->unknown_48 == 1)
        return 0;
    result = func_0019C5D0(arg0);
    if (result != 0)
        return result;
    arg0->unknown_4C = 0;
    arg0->unknown_48 = 0;
    func_0019C5B0(1);
    result = func_0019C630(arg0);
    func_0019C5B0(0);
    return result;
}
