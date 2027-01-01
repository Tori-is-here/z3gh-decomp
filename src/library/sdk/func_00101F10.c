#include "common.h"

typedef struct Object {
    s32 unknown_00;
    u8 pad_04[0xC];
    u32 unknown_10;
    u8 pad_14[0xC];
    s32 unknown_20;
} Object;

u32 func_00101960(u32);
void func_00101868(s32 *);

void func_00101F10(Object *arg0, u32 arg1, s32 arg2)
{
    u32 temp_s1;

    temp_s1 = func_00101960(arg1);
    func_00101868(arg0);
    if (arg0->unknown_10 != 0xFFFFFFFF) {
        arg0->unknown_10 = temp_s1;
    }
    arg0->unknown_20 = arg2;
    arg0->unknown_00 = (((arg0->unknown_00 & ~0xC) | 8) & ~1) | 0x100;
}
