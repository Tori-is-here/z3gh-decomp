#include "common.h"

typedef struct Object {
    u8 pad_00[0x920];
    s32 unknown_920;
} Object;

s32 func_00191F78(u8 *);
s32 func_00191D58(u8 *, s32);

extern s32 D_0041EE10;

s32 func_0019FA28(Object *arg0, s32 *arg1)
{
    s32 temp_v1;
    *arg1 = -1;
    if (func_00191F78(arg0) != 0) {
        return func_00191D58(0, -0xFFFEE5);
    }
    temp_v1 = arg0->unknown_920;
    if (temp_v1 != 0) {
        *arg1 = *(s32 *)((u8 *)&D_0041EE10 + (temp_v1 * 4));
    }
    return 0;
}
