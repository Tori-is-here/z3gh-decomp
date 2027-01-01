#include "common.h"

typedef struct Object {
    u8 pad_00[0x31E8];
    s32 unknown_31E8;
} Object;

s32 func_00191F78(u8 *);
s32 func_00191D58(u8 *, s32);

s32 func_0019D168(Object *arg0, s32 arg1)
{
    if (func_00191F78(arg0) != 0) {
        return func_00191D58(0, -0xFFFEAF);
    }
    arg0->unknown_31E8 = arg1;
    return 0;
}
