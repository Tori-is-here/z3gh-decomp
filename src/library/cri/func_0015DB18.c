#include "common.h"

typedef struct Object {
    s8 unknown_00;
    s8 unknown_01;
    s8 unknown_02;
    s8 unknown_03;
    u8 pad_04[0x28];
    s32 unknown_2C;
    s32 unknown_30;
    u8 pad_34[8];
    s32 unknown_3C;
} Object;

s32 func_0015C980(Object *);
s32 func_0015CA30(Object *);

void func_0015DB18(Object *arg0)
{
    s32 count;

top:
    if (arg0->unknown_03 == 0) {
        while ((count = func_0015C980(arg0)) != 0) {
            arg0->unknown_2C += count;
            if (arg0->unknown_30 >= arg0->unknown_3C) {
                arg0->unknown_03 = 1;
                goto top;
            }
        }
    } else {
        if (func_0015CA30(arg0) > 0)
            arg0->unknown_01 = 3;
    }
}
