#include "common.h"

typedef struct Object {
    u8 pad_00[0x44];
    s32 unknown_44;
    u8 pad_48[0x1BAC];
    s32 unknown_1BF4;
} Object;

s32 func_00191F78(u8 *);
s32 func_00191D58(u8 *, s32);
s32 func_0018FE78(s32, s32);
void func_0018FE58(s32, s32, s32);

s32 func_0019C920(Object *arg0)
{
    s32 temp_s0;

    if (func_00191F78(arg0) != 0) {
        return func_00191D58(0, -0xFFFECB);
    }
    temp_s0 = arg0->unknown_1BF4;
    if (func_0018FE78(arg0, temp_s0) == 1) {
        return 0;
    }
    func_0018FE58(arg0, temp_s0, 1);
    arg0->unknown_44 = 1;
    return 0;
}
