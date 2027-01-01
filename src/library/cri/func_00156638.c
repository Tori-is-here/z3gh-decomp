#include "common.h"

typedef struct Object {
    u8 pad_00[0x4];
    u8 *unknown_04;
    u8 pad_08[0x4];
    s32 unknown_0C;
    s32 unknown_10;
    s32 unknown_14;
    u8 pad_18[0x18];
    s32 unknown_30;
    s32 unknown_34;
    s32 unknown_38;
    s32 unknown_3C;
    s32 unknown_40;
} Object;

s32 func_001572C0(s32, s32, s32, s32, s32, s32);
s32 func_00157418(s32);
void func_0015E080(void *, s32, s32, s32, s32);
s8 func_0015E150(u8 *);
void func_0015E0F8(void *);

s32 func_00156638(Object *arg0, s32 arg1, s32 arg2)
{
    s32 stack[68];
    s32 temp_v0;

    if (!(func_001572C0(arg1, arg2, stack, &stack[64], &stack[65], &stack[66]) >= 0)) {
        return -3;
    }
    arg0->unknown_30 = stack[65];
    arg0->unknown_34 = stack[64];
    temp_v0 = func_00157418(arg1);
    arg0->unknown_38 = temp_v0;
    arg0->unknown_14 = 0;
    arg0->unknown_40 = stack[66];
    arg0->unknown_3C = stack[65];
    func_0015E080(arg0->unknown_04, temp_v0, arg0->unknown_34, stack[65], stack[66]);
    if (func_0015E150(arg0->unknown_04) == 4) {
        func_0015E0F8(arg0->unknown_04);
        return -1;
    }
    arg0->unknown_0C = stack[66];
    arg0->unknown_10 = (stack[66] << 0xB);
    return 0;
}
