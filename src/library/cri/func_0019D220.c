#include "common.h"

void func_00191D58(s32, s32, s32);
s32 func_00191F78();
void func_0019AC50(s32);
void func_0019DF20(s32, s32, s32);

void func_0019D220(s32 arg0)
{
    if (func_00191F78() != 0) {
        func_00191D58(0, 0xFF000153, 1);
        return;
    }
    func_0019DF20(arg0, 0x2F, 1);
    func_0019AC50(arg0);
}
