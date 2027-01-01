#include "common.h"

s32 func_00191F78(u8 *);
s32 func_00191D58(u8 *, s32);
s32 func_001A07E0(s32, s32, s32, s32, s32);

void func_0019C830(u8 *arg0, s32 arg1)
{
    if (func_00191F78(arg0) != 0) {
        func_00191D58(NULL, -0xFFFECC);
        return;
    }
    func_001A07E0((s32)arg0, 0, 9, arg1, 0);
}
