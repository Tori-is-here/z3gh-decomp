#include "common.h"

typedef struct Object {
    u8 pad_00[0x4];
    s32 unknown_04;
    u8 pad_08[0x38];
    u32 unknown_40;
} Object;

s32 func_0019BF18(Object *arg0)
{
    if (!(arg0->unknown_04 != 0)) {
        return -1;
    }
    return (arg0->unknown_40 >= 0x32D8) ? 0 : -1;
}
