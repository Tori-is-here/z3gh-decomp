#include "common.h"

s32 func_00191F78(u8 *);
s32 func_00191D58(u8 *, s32);
void *func_0019EEB8(s32, s32 *, void *);

void func_0019EE40(u8 *arg0, s32 *arg1, void *arg2)
{
    if (func_00191F78(arg0) != 0) {
        func_00191D58(NULL, -0xFFFED8);
        return;
    }
    func_0019EEB8((s32)arg0, arg1, arg2);
}
