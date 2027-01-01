#include "common.h"

typedef struct Object {
    u8 pad_00[0x1];
    s8 unknown_01;
    s8 unknown_02;
    u8 pad_03[0x5];
    s32 unknown_08;
    u8 pad_0C[0x54];
    s16 unknown_60;
    u8 pad_62[0x4A];
    s8 unknown_AC;
    u8 pad_AD[0x3];
    s32 unknown_B0;
    s32 unknown_B4;
    s32 unknown_B8;
    s32 unknown_BC;
    s32 unknown_C0;
} Object;

void ADXERR_CallErrFunc1(s8 *);
void adxt_stop(void *);
s32 func_001572C0(s32, s32, s32, s32, s32, s32);
void func_00155770(s32, s32, s32, s32);
void func_001555F8(s32, s32);
void func_00160FF0(u8 *, s8);

extern s8 D_00419598;
extern s32 D_004195C8;

void ADXT_StartAfs(Object *arg0, s32 arg1, s32 arg2)
{
    s32 stack[8];

    if (arg0 == 0) {
        ADXERR_CallErrFunc1(&D_00419598);
        return;
    }
    adxt_stop(arg0);
    if (func_001572C0(arg1, arg2, arg0->unknown_B0, &stack[4], &stack[5], &stack[6]) != 0) {
        return;
    }
    if (arg0->unknown_08 == 0) {
        func_00155770(arg1, arg2, stack, 0x10);
        func_001555F8((s32)&D_004195C8, stack);
        arg0->unknown_60 = -1;
        arg0->unknown_01 = 6;
        return;
    }
    arg0->unknown_B4 = arg0->unknown_B0;
    arg0->unknown_B8 = stack[4];
    arg0->unknown_BC = stack[5];
    arg0->unknown_C0 = stack[6];
    arg0->unknown_01 = 1;
    arg0->unknown_AC = 1;
    arg0->unknown_02 = 1;
    func_00160FF0(arg0, 0);
}
