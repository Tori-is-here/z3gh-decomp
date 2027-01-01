#include "common.h"

typedef struct Object {
    s32 unknown_00;
    s32 unknown_04;
    u32 unknown_08;
} Object;

void func_00109738(void *, s32);

extern s32 D_004148D8;

s32 func_00108170(void *arg0, Object *arg1, s32 arg2, u32 arg3)
{
    s32 temp_v0;
    u32 temp_a0;

    temp_v0 = ((u32)((arg1->unknown_08 + arg3) - 1) / arg3) * arg3;
    temp_a0 = temp_v0 + arg2;
    if ((u32)(arg1->unknown_00 + arg1->unknown_04) >= temp_a0) {
        arg1->unknown_08 = temp_a0;
        return temp_v0;
    }
    func_00109738(arg0, (s32)&D_004148D8);
    return 0;
}
