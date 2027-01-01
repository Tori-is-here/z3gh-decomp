#include "common.h"

typedef struct Object {
    u8 pad_00[0x4];
    s16 unknown_04;
    s16 unknown_06;
} Object;

void func_0015BC70(Object *arg0, s16 arg1, s16 arg2)
{
    arg0->unknown_04 = arg1;
    arg0->unknown_06 = arg2;
}
