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
    u8 pad_8C[0x18];
    s32 unknown_A4;
    s32 unknown_A8;
} Object;

s32 func_0015B230(u8 *);
s32 func_0015B0F8(u8 *);
s32 func_00159D48(s32);
s32 ADXT_GetNumSmplObuf(s32, s32);
s32 func_0015B2A8(u8 *);
s32 func_0015B260(u8 *);

void func_0015FD60(Object *arg0, s32 *arg1, s32 *arg2)
{
    s32 temp_s0;
    s32 temp_s1;
    s32 temp_v0_2;
    u8 temp_v0;

    temp_v0 = arg0->unknown_01;
    if ((u32)(temp_v0 - 3) < 2U) {
        *arg2 = func_0015B230(arg0->unknown_04);
        temp_s1 = func_0015B0F8(arg0->unknown_04);
        temp_s0 = func_00159D48(arg0->unknown_0C);
        *arg1 =
            (temp_s1 - ((temp_s0 - arg0->unknown_A8) + ADXT_GetNumSmplObuf((s32)arg0, 0))) + arg0->unknown_A4;
    } else {
        if ((s8)temp_v0 == 5) {
            *arg1 = func_0015B2A8(arg0->unknown_04);
            *arg2 = func_0015B230(arg0->unknown_04);
            temp_v0_2 = *arg1 * (0x10 / func_0015B260(arg0->unknown_04));
            *arg1 = temp_v0_2;
            *arg1 = temp_v0_2 + arg0->unknown_A4;
        } else {
            *arg1 = 0;
            *arg2 = 1;
        }
    }
    *arg1 += arg0->unknown_88;
}
