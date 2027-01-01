#include "common.h"

typedef struct Object {
    u8 pad_00[0x44];
    s32 unknown_44;
    s32 unknown_48;
} Object;

s32 func_0019AE30(Object *arg0)
{
    if (!((u32)(arg0->unknown_48 - 1) < 4)) {
        return 1;
    }
    return arg0->unknown_44 == 0;
}
