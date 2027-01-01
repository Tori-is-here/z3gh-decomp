#include "common.h"

typedef struct Object {
    u8 pad_00[0x8];
    u16 unknown_08;
    u16 unknown_0A;
} Object;

void func_0015BC90(Object *arg0, u16 *arg1, u16 *arg2)
{
    *arg1 = arg0->unknown_08;
    *arg2 = arg0->unknown_0A;
}
