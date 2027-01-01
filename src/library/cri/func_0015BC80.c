#include "common.h"

typedef struct Object {
    u8 pad_00[0x8];
    s16 unknown_08;
    s16 unknown_0A;
} Object;

void func_0015BC80(Object *arg0, s16 arg1, s16 arg2)
{
    arg0->unknown_08 = arg1;
    arg0->unknown_0A = arg2;
}
