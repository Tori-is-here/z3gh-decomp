#include "common.h"

typedef struct Object {
    u8 pad_00[0x14];
    s32 unknown_14;
    s32 unknown_18;
} Object;

s32 func_0019FB68(s32, s32, s32);

s32 func_0019FB30(s32 arg0, Object *arg1)
{
    if (arg1 == 0) {
        return 0;
    }
    return func_0019FB68(arg0, arg1->unknown_14, arg1->unknown_18);
}
