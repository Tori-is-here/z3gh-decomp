#include "common.h"

s32 func_00191F78(u8 *);
s32 func_00191D58(u8 *, s32);
s32 func_0019AC50(void *);

void func_0019AC08(u8 *arg0)
{
    if (func_00191F78(arg0) != 0) {
        func_00191D58(NULL, -0xFFFEBD);
        return;
    }
    func_0019AC50(arg0);
}
