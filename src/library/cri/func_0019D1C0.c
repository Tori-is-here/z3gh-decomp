#include "common.h"

typedef struct Object {
    u8 pad_00[0x31E8];
    void *unknown_31E8;
} Object;

s32 func_00191F78(u8 *);
s32 func_00191D58(u8 *, s32);

s32 func_0019D1C0(Object *arg0, s32 arg1)
{
    if (func_00191F78(arg0) != 0) {
        return func_00191D58(0, -0xFFFEAE);
    }
    (*(s32 *)((u8 *)arg0->unknown_31E8 + 0xDB0)) = arg1;
    return 0;
}
