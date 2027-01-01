#include "common.h"

extern s32 D_003A634C;
extern s32 D_003A6348;

typedef struct Client {
    u8 pad_00[0x24];
    s32 server;
} Client;

extern Client D_00430C40;
extern s32 D_00430CC0[];
extern s32 D_00432200[];

s32 PollSema(s32);
s32 SignalSema(s32);
s32 sceSifCallRpc(void *, s32, s32, void *, s32, void *, s32, void (*)(void *), void *);
void func_00119E88(void *);

s32 func_0011A238(s32 arg0, s32 arg1, s32 arg2)
{
    if (D_00430C40.server == 0)
        return -100;
    if (PollSema(D_003A634C) < 0)
        return -200;
    D_00430CC0[0] = arg0;
    D_00430CC0[4] = arg1;
    D_00430CC0[5] = arg2;
    if (sceSifCallRpc(&D_00430C40, 4, 1, D_00430CC0, 48, D_00432200, 4, func_00119E88, NULL) != 0) {
        SignalSema(D_003A634C);
        return -91;
    }
    D_003A6348 = 4;
    return 0;
}
