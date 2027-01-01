#include "common.h"

typedef struct Object {
    s32 unknown_00;
    u8 pad_04[0x1C];
    s32 unknown_20;
    u8 pad_24[0xC];
    u32 unknown_30;
} Object;

u32 func_00101960(u32);
void func_00101868(s32 *);

void func_00101CF0(Object *arg0, u32 arg1)
{
    u32 temp_s1;

    temp_s1 = func_00101960(arg1);
    func_00101868(arg0);
    if (arg0->unknown_30 != 0xFFFFFFFF) {
        arg0->unknown_30 = temp_s1;
    }
    arg0->unknown_20 = 0;
    arg0->unknown_00 = (arg0->unknown_00 & ~0xC) | 0x105;
}
