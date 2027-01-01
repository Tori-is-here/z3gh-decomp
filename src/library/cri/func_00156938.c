#include "common.h"

typedef struct Object {
    u8 pad_00[0x1];
    s8 unknown_01;
    u8 pad_02[0x1];
    s8 unknown_03;
    u8 *unknown_04;
    u8 pad_08[0x4];
    s32 unknown_0C;
    u8 pad_10[0x4];
    s32 unknown_14;
    s32 unknown_18;
    s32 unknown_1C;
    s32 unknown_20;
    u8 pad_24[0x8];
    s32 unknown_2C;
    s32 unknown_30;
} Object;

s8 func_0015E150(u8 *);
void func_0015E2B8(void *);
void func_00153988(void);
void func_0015E318(void *, s32);
void func_0015EA38(void *, void *);
s32 func_0015E938(void *, s32);
void func_0015E960(void *, s8);
s32 func_0015E158(void *, s32);
s32 func_0015E208(void *, s32);
void func_001539A0(void);

s32 func_00156938(Object *arg0, s32 arg1, void *arg2)
{
    s32 temp_a2;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 var_s0;

    if (func_0015E150(arg0->unknown_04) != 1) {
        func_0015E2B8(arg0->unknown_04);
    }
    func_00153988();
    temp_a2 = arg0->unknown_14;
    temp_v0 = arg0->unknown_0C - temp_a2;
    arg0->unknown_20 = 0;
    temp_v0_2 = (arg1 < temp_v0) ? arg1 : temp_v0;
    arg0->unknown_18 = (s32)(arg0->unknown_30 + temp_a2);
    arg0->unknown_1C = temp_v0_2;
    if (temp_v0_2 == 0) {
        arg0->unknown_01 = 3;
        var_s0 = 0;
    } else {
        func_0015E318(arg0->unknown_04, -1);
        func_0015EA38(arg0->unknown_04, arg2);
        func_0015E938(arg0->unknown_04, arg0->unknown_2C);
        arg0->unknown_01 = 2;
        arg0->unknown_03 = 0;
        func_0015E960(arg0->unknown_04, 0);
        func_0015E158(arg0->unknown_04, arg0->unknown_14);
        func_0015E208(arg0->unknown_04, arg0->unknown_1C);
        var_s0 = arg0->unknown_1C;
    }
    func_001539A0();
    return var_s0;
}
