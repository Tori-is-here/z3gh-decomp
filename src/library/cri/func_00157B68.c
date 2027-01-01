#include "common.h"

typedef struct Object {
    u8 pad_00[0x94];
    s32 unknown_94;
    u8 pad_98[0x18];
    s32 unknown_B0;
} Object;

void ADXERR_CallErrFunc1(s8 *);
s32 func_001572C0(s32, s32, s32, s32, s32, s32);
s32 func_0016AE80(s32, s32, s32, s32, s32);
s32 func_00157418(s32);
void func_00155770(s32, s32, s32, s32);
void func_001555F8(s32, s32);

extern s8 D_00418268;
extern s32 D_00418298;

void func_00157B68(Object *arg0, s32 arg1, s32 arg2)
{
    s32 stack[8];
    s32 temp_s2;

    temp_s2 = arg0->unknown_94;
    if (arg0 == 0) {
        ADXERR_CallErrFunc1(&D_00418268);
        return;
    }
    if (func_001572C0(arg1, arg2, arg0->unknown_B0, &stack[4], &stack[5], &stack[6]) == 0) {
        func_0016AE80(temp_s2, func_00157418(arg1), stack[4], stack[5], stack[6]);
        return;
    }
    func_00155770(arg1, arg2, stack, 0x10);
    func_001555F8((s32)&D_00418298, stack);
}
