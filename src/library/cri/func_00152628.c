#include "common.h"

typedef struct Object {
    u8 pad_00[0x4];
    s32 unknown_04;
    s32 unknown_08;
    u8 pad_0C[0x80];
    s32 unknown_8C;
} Object;

void func_00162FE8(s32);

void func_00152628(Object *arg0)
{
    if (arg0->unknown_04 == 3) {
        func_00162FE8(arg0->unknown_08);
        arg0->unknown_8C = 0;
        arg0->unknown_04 = 0;
    }
}
