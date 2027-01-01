#include "common.h"

void _sceFsIobSemaMK(void);
s32 WaitSema(s32);
s32 SignalSema(s32);

extern s32 D_003A30C8;
extern s32 D_0042C5C0;

s32 get_iob(u32 arg0)
{
    u32 var_s0;

    _sceFsIobSemaMK();
    WaitSema(D_003A30C8);
    var_s0 = arg0;
    if (var_s0 >= 0x20) {
        SignalSema(D_003A30C8);
        return 0;
    }
    var_s0 *= 0x10;
    var_s0 = (var_s0 + (u8 *)&D_0042C5C0);
    SignalSema(D_003A30C8);
    return var_s0;
}
