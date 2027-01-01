#include "common.h"

void func_0018EEA8(s32, s32);
void func_00191D58(s32, s32);
s32 func_00191F78();

void func_0019CAF8(s32 arg0, s32 arg1)
{
    if (func_00191F78() != 0) {
        func_00191D58(0, 0xFF000139);
        return;
    }
    func_0018EEA8(arg0, arg1);
}
