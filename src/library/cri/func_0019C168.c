#include "common.h"

typedef struct Object {
    s32 unknown_00;
    s32 unknown_04;
    s32 unknown_08;
    s32 unknown_0C;
    s32 unknown_10;
    s32 unknown_14;
    s32 unknown_18;
    s32 unknown_1C;
    s32 unknown_20;
    s32 unknown_24;
    s32 unknown_28;
    s32 unknown_2C;
} Object;

void func_0017CD68(s32, s32, u32);

void func_0019C168(Object *arg0)
{
    func_0017CD68(arg0, 0, 0x10);
    arg0->unknown_1C = 1;
    arg0->unknown_00 = 0;
    arg0->unknown_04 = 0;
    arg0->unknown_08 = 0;
    arg0->unknown_0C = 0;
    arg0->unknown_10 = 0;
    arg0->unknown_14 = 0;
    arg0->unknown_18 = 0;
    arg0->unknown_20 = 0;
    arg0->unknown_24 = -1;
    arg0->unknown_28 = -1;
    arg0->unknown_2C = -1;
}
