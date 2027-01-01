#include "common.h"

void func_0018E4F0(s32, s32);
s32 func_00191D58(s32, s32);
s32 func_00191F78();
void func_001A0040(s32, s32);

s32 func_0019AC60(s32 arg0, s32 arg1)
{
    if (func_00191F78() != 0) {
        return func_00191D58(0, 0xFF000144);
    }
    func_001A0040(arg0, arg1);
    func_0018E4F0(arg0, arg1);
    return 0;
}
