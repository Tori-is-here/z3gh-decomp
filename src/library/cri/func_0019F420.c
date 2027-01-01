#include "common.h"

s32 func_00191F78(u8 *);
s32 func_00191D58(u8 *, s32);
s32 func_0019E0E8(s32, s32);
void func_0019F488(s32);

s32 func_0019F420(u8 *arg0)
{
    if (func_00191F78(arg0) != 0) {
        return func_00191D58(0, -0xFFFED6);
    }
    if (func_0019E0E8(arg0, 0x47) == 1) {
        return 0;
    }
    func_0019F488(arg0);
    return 0;
}
