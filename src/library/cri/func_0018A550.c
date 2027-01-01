#include "common.h"

s32 func_00188190(void *);
s32 func_0018B740(s32, ...);
void func_0018AA88(void *, s8);
void func_00186980(void *, s32);
void func_00186CC0(void *);
void func_0016B058(void *);
void func_00183158(void *);

extern s32 D_0041E430;

void func_0018A550(void *arg0)
{
    void **temp_v0;

    if (func_00188190(arg0) == 0) {
        func_0018B740((s32)&D_0041E430, 1);
        return;
    }
    func_0018AA88(arg0, 1);
    func_00186980(arg0, (*(s32 *)((u8 *)arg0 + 0x1D4)));
    func_00186CC0(arg0);
    func_0016B058((*(void **)((u8 *)arg0 + 0x4C)));
    temp_v0 = (*(void ***)((u8 *)arg0 + 0x1D0));
    if (temp_v0 != 0) {
        (*(void (**)(void **))((u8 *)*temp_v0 + 0x14))(temp_v0);
    }
    func_00183158(arg0);
}
