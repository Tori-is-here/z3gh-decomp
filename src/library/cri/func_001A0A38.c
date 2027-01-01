#include "common.h"

typedef struct Object {
    u8 pad_00[0x10];
    s32 unknown_10;
} Object;

void func_001A0A38(Object *arg0, s32 arg1)
{
    if (arg1 > 0) {
        arg0->unknown_10 = arg1;
    }
}
