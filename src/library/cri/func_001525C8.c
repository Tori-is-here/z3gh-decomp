#include "common.h"

typedef struct Object {
    u8 pad_00[0x4];
    s32 unknown_04;
} Object;

void func_001525C8(Object *arg0)
{
    if (arg0->unknown_04 == 0) {
        arg0->unknown_04 = 1;
    }
}
