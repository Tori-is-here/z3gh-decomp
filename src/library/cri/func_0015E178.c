#include "common.h"

typedef struct Object {
    u8 pad_00[0x8];
    s32 unknown_08;
    u8 pad_0C[0x4C];
    s32 unknown_58;
} Object;

s32 func_0015E178(Object *arg0)
{
    if (arg0->unknown_08 != 0) {
        return arg0->unknown_58;
    }
    return 0;
}
