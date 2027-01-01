#include "common.h"

typedef struct Client {
    u8 pad_00[0x24];
    s32 server;
    s32 unknown_28;
    s32 unknown_2C;
    s32 unknown_30;
} Client;

extern Client D_00430C40;
extern s32 D_003A634C;
extern s32 D_003A6348;
extern u8 D_00432200[];

s32 sceSifWriteBackDCache(void *, s32);
s32 FlushCache_0010A4E0(s32);
s32 PollSema(s32);
s32 SignalSema(s32);
void func_00119E88(void);
void func_0011A720(void *);
s32 sceSifCallRpc(void *, u32, u32, void *, s32, void *, s32, void (*)(void *), void *);

typedef struct Packet {
    s32 unknown_00;
    s32 unknown_04;
    s32 unknown_08;
    s32 unknown_0C;
    s32 unknown_10;
    s32 unknown_14;
    s32 unknown_18;
    u8 *unknown_1C;
} Packet;

extern Packet D_00430CC0;
extern u8 D_00431140[];
extern void *D_00430C68;
extern void *D_00430C6C;
extern void *D_00430C70;

s32 func_0011A778(s32 arg0, s32 arg1, void *arg2, void *arg3, void *arg4)
{
    if (D_00430C40.server == 0)
        return -100;
    if (PollSema(D_003A634C) < 0)
        return -200;
    D_00430CC0.unknown_04 = arg0;
    D_00430CC0.unknown_08 = arg1;
    D_00430CC0.unknown_1C = D_00431140;
    if (arg2 != NULL)
        D_00430CC0.unknown_14 = 1;
    else
        D_00430CC0.unknown_14 = 0;
    if (arg3 != NULL)
        D_00430CC0.unknown_10 = 1;
    else
        D_00430CC0.unknown_10 = 0;
    if (arg4 != NULL)
        D_00430CC0.unknown_0C = 1;
    else
        D_00430CC0.unknown_0C = 0;
    D_00430C68 = arg2;
    D_00430C6C = arg3;
    D_00430C70 = arg4;
    sceSifWriteBackDCache(D_00431140, 0xC0);
    if (sceSifCallRpc(&D_00430C40, 1, 1, &D_00430CC0, 48, D_00432200, 4, func_0011A720, D_00431140) != 0) {
        SignalSema(D_003A634C);
        return -91;
    }
    D_003A6348 = 1;
    return 0;
}
