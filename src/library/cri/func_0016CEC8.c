#include "common.h"

typedef struct Object {
    u8 pad_00[0x3];
    s8 unknown_03;
    void *unknown_04;
} Object;

typedef struct Object2 {
    u8 pad_00[0xE8];
    s32 unknown_E8;
    s32 unknown_EC;
    s32 unknown_F0;
} Object2;

void ADXERR_CallErrFunc1(s8 *);
void func_0016CBA0(s32, s32, s32);

extern s8 D_0041BD68;
extern s8 D_0041BD98;

void func_0016CEC8(Object *arg0, s32 arg1, s32 arg2)
{
    s32 temp_a0;
    Object2 *temp_s0;

    if (arg0 == 0) {
        ADXERR_CallErrFunc1(&D_0041BD68);
        return;
    }
    temp_s0 = (*(void **)((u8 *)arg0->unknown_04 + 4));
    temp_a0 = temp_s0->unknown_E8;
    if ((arg0->unknown_03 < 2) || (temp_a0 == 0)) {
        ADXERR_CallErrFunc1(&D_0041BD98);
        return;
    }
    func_0016CBA0(temp_a0, arg1, arg2);
    temp_s0->unknown_EC = arg1;
    temp_s0->unknown_F0 = arg2;
}
