#include "common.h"

typedef struct Object {
    u8 pad_00[0x30];
    s32 unknown_30;
    u8 pad_34[0x23];
    s8 unknown_57;
} Object;

s32 func_0019E0E8(void *, s32);
s32 func_00196288(void *, Object *);
void func_0019DF20(void *, s32, s32);
void func_00196348(void *, Object *, s32, s32);

void func_001961A8(void *arg0, Object *arg1, s32 arg2, s32 arg3)
{
    s32 state = func_0019E0E8(arg0, 0x34);

    if (state == 0 && (arg2 >= 0 || arg1->unknown_30 == 0 || arg1->unknown_57 != 0 ||
                       (arg3 != 0 && func_00196288(arg0, arg1) != 0))) {
        state = 1;
        func_0019DF20(arg0, 0x34, 1);
    }
    if (state == 1)
        func_00196348(arg0, arg1, arg2, arg3);
}
