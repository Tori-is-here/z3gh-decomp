#include "common.h"

typedef struct Object {
    u8 pad_00[0x4];
    u8 *unknown_04;
    u8 pad_08[0x24];
    s32 unknown_2C;
    s32 unknown_30;
    s32 unknown_34;
} Object;

s32 func_00152290(u8 *);
s32 func_00152668(void *);
s32 func_00152670(void *);

void func_0015AC28(Object *arg0)
{
    s32 temp_a0;
    s32 temp_s0;
    s32 temp_s0_2;
    s32 temp_s0_3;
    s32 temp_s3;
    s32 temp_v0;
    u8 *temp_s1;

    temp_s1 = arg0->unknown_04;
    temp_s0 = func_00152290(temp_s1);
    temp_s3 = func_00152668(temp_s1);
    temp_v0 = func_00152670(temp_s1);
    temp_a0 = arg0->unknown_34;
    temp_s0_2 = temp_s0 - temp_a0;
    temp_s0_3 = (temp_v0 < temp_s0_2) ? temp_v0 : temp_s0_2;
    arg0->unknown_2C = (arg0->unknown_2C + temp_s0_3);
    arg0->unknown_30 = (arg0->unknown_30 + temp_s3);
    arg0->unknown_34 = (temp_a0 + temp_s0_3);
}
