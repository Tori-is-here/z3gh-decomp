#include "common.h"

typedef struct Object {
    u8 pad_00[0x1];
    u8 unknown_01;
    u8 pad_02[0x2];
    u8 *unknown_04;
    u8 pad_08[0x4];
    s32 unknown_0C;
    u8 pad_10[0x78];
    s32 unknown_88;
} Object;

s32 func_00159D30(s32);
s32 func_0015B2A8(u8 *);
s32 func_0015B230(u8 *);
s32 func_0015B260(u8 *);

void func_0015FC98(Object *arg0, s32 *arg1, s32 *arg2)
{
    u8 temp_v0;

    temp_v0 = arg0->unknown_01;
    if ((u32)(temp_v0 - 3) < 2U) {
        func_00159D30(arg0->unknown_0C);
    } else {
        if ((s8)temp_v0 == 5) {
            *arg1 = func_0015B2A8(arg0->unknown_04);
            *arg2 = func_0015B230(arg0->unknown_04);
            *arg1 *= 0x10 / func_0015B260(arg0->unknown_04);
        } else {
            *arg1 = 0;
            *arg2 = 1;
        }
    }
    *arg1 += arg0->unknown_88;
}
