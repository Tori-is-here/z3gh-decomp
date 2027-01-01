#include "common.h"

typedef struct Object {
    u8 pad_00[0x14];
    s32 unknown_14;
    u8 pad_18[0x18];
    s32 unknown_30;
} Object;

void func_0015E318(Object *arg0, s32 arg1)
{
    if (arg1 >= 0) {
        arg0->unknown_30 = arg1;
        return;
    }
    arg0->unknown_30 = (s32)arg0->unknown_14;
}
