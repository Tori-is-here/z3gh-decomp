#include "common.h"

s32 func_00191D58(s32, s32);
s32 func_00191F78();

s32 func_0019E460(void *arg0, void **arg1, s32 *arg2)
{
    if (func_00191F78() != 0) {
        return func_00191D58(0, 0xFF00011C);
    }
    if ((*(s32 *)((u8 *)arg0 + 0x78)) != 0) {
        *arg1 = arg0 + 0x10C;
        *arg2 = (*(s32 *)((u8 *)arg0 + 0x108));
    } else {
        *arg1 = NULL;
        *arg2 = 0;
    }
    return 0;
}
