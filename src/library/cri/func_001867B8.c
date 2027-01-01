#include "common.h"

typedef struct Object {
    u8 pad_00[0x80];
    s32 unknown_80;
    s32 unknown_84;
} Object;

void func_001867B8(Object *arg0)
{
    arg0->unknown_80 = 0;
    arg0->unknown_84 = 0;
}
