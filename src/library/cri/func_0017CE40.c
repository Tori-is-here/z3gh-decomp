#include "common.h"

typedef struct Object {
    u8 pad_00[0x10];
    s32 unknown_10;
} Object;

s32 func_0017EF68(s32 *);
s32 func_0017ED98(s32, s32);

s32 func_0017CE40(Object *arg0, s32 arg1)
{
    if (func_0017EF68(arg0) != 0) {
        return func_0017ED98(0, -0xFDFCFE);
    }
    arg0->unknown_10 = arg1;
    return 0;
}
