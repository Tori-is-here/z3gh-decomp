#include "common.h"

typedef struct Object {
    u8 pad_00[0x50];
    s32 unknown_50;
} Object;

void func_00191D58(s32, s32);
s32 func_00191F78();

s32 func_0019AA08(Object *arg0)
{
    if (func_00191F78() != 0) {
        func_00191D58(0, 0xFF000141);
        return 0;
    }
    return arg0->unknown_50;
}
