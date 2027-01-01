#include "common.h"

typedef struct Object {
    u8 pad_00[0x2C8];
    s32 unknown_2C8;
    u8 pad_2CC[0xC];
    s32 unknown_2D8;
    s32 unknown_2DC;
} Object;

s32 func_00191F78(u8 *);
s32 func_00191D58(u8 *, s32);
void func_0019DF20(s32, s32, s32);

s32 func_0019F2A8(u8 *arg0, s32 arg1, s32 arg2, s32 arg3)
{
    Object *temp_s0;

    if (func_00191F78(arg0) != 0) {
        return func_00191D58(0, -0xFFFED7);
    }
    temp_s0 = arg0 + 0xCC0;
    if (arg1 != 0) {
        temp_s0->unknown_2C8 = arg1;
        temp_s0->unknown_2D8 = arg2;
        temp_s0->unknown_2DC = arg3;
        func_0019DF20(arg0, 0xF, 5);
        func_0019DF20(arg0, 0x47, 0);
    } else {
        func_0019DF20(arg0, 0x47, 1);
        func_0019DF20(arg0, 0xF, 1);
        temp_s0->unknown_2DC = arg3;
        temp_s0->unknown_2D8 = arg2;
        temp_s0->unknown_2C8 = 0;
    }
    return 0;
}
