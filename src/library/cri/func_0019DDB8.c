#include "common.h"

typedef struct Object {
    u8 pad_00[0x48];
    s32 unknown_48;
} Object;

void func_00191D58(s32, s32);
s32 func_00191F78();

s32 func_0019DDB8(Object *arg0)
{
    if (func_00191F78() != 0) {
        func_00191D58(0, 0xFF000111);
    }
    return arg0->unknown_48;
}
