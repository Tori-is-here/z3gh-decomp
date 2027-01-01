#include "common.h"

void func_00155668(s32, s8 *, u8 *);

void func_00128628(s8 *, s32 *, s32);
s32 strlen_001284F0(s8 *);
extern s32 D_00417B18;

void func_00155770(s32 arg0, s32 arg1, s8 *arg2, u8 *arg3)
{
    s8 *temp_s0;

    func_00155668(arg0, arg2, arg3);
    func_00128628(arg2, &D_00417B18, (arg3 - strlen_001284F0(arg2)) - 1);
    temp_s0 = &arg2[strlen_001284F0(arg2)];
    func_00155668(arg1, temp_s0, 4 - strlen_001284F0(arg2));
}
