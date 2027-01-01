#include "common.h"

typedef struct Object {
    s32 unknown_00;
    u8 pad_04[0xC];
    u32 unknown_10;
    u8 pad_14[0xC];
    s32 unknown_20;
} Object;

u32 func_00101960(u32);
void func_00101868(Object *);

void func_00101E90(Object *arg0, u32 arg1, s32 arg2)
{
    u32 value = func_00101960(arg1);

    func_00101868(arg0);
    if (arg0->unknown_10 != 0xFFFFFFFF)
        arg0->unknown_10 = value;
    arg0->unknown_20 = arg2;
    arg0->unknown_00 &= ~0xC;
    arg0->unknown_00 &= ~1;
    arg0->unknown_00 |= 0x100;
}
