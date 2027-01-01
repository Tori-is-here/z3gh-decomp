#include "common.h"

typedef struct Object {
    u8 pad_00[0x1C0];
    s32 unknown_1C0;
    s32 unknown_1C4;
    s32 unknown_1C8;
    s32 unknown_1CC;
} Object;

void func_00186D70(void *, s8 *);

void func_00186DE8(Object *arg0, s8 *arg1)
{
    func_00186D70(arg0, arg1);
    arg0->unknown_1C0 = 1;
    arg0->unknown_1C8 = 0;
    arg0->unknown_1CC = 0xFFFFF;
    arg0->unknown_1C4 = 0;
}
