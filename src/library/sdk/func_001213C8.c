#include "common.h"

typedef struct Object {
    s32 unknown_00;
    s32 unknown_04;
    s32 unknown_08;
    u32 unknown_0C;
} Object;

void func_001213C8(u32 *arg0, Object *arg1)
{
    u32 bits = *arg0;
    u32 fraction = bits & 0x7FFFFF;
    s32 exponent = (bits >> 23) & 0xFF;

    arg1->unknown_04 = bits >> 31;
    if (exponent == 0) {
        arg1->unknown_00 = 2;
        return;
    }
    arg1->unknown_08 = exponent - 127;
    arg1->unknown_00 = 3;
    arg1->unknown_0C = (fraction << 7) | 0x40000000;
}
