#include "common.h"

s32 func_00191F78(u8 *);
s32 func_00191D58(u8 *, s32);
s32 func_0019FCF0(s32, s32, s32, s32, s32);

s32 func_0019FC28(u8 *arg0, s32 arg1, s32 arg2, s32 *arg3)
{
    s32 temp_v0;
    u8 *temp_a2;

    *arg3 = 0;
    temp_v0 = func_00191F78(arg0);
    temp_a2 = arg0 + 0x9A0;
    if (temp_v0 != 0) {
        return func_00191D58(NULL, -0xFFFEDA);
    }
    if ((*(s32 *)((u8 *)temp_a2 + 0x38)) == 0) {
        *arg3 = 1;
        return temp_v0;
    }
    if ((*(s32 *)((u8 *)arg0 + 0x4C)) != 4) {
        *arg3 = 0;
        return temp_v0;
    }
    func_0019FCF0((s32)arg0, arg1, arg2, (s32)arg3, (*(s32 *)((u8 *)temp_a2 + 0xB4)));
    return 0;
}
