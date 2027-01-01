#include "common.h"

s32 sceSifCallRpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);

typedef struct Client {
    u8 pad_00[0x24];
    s32 server;
} Client;

typedef struct Packet {
    s32 file;
    s32 pad_04[2];
    s32 size;
    s32 pad_10[2];
    void *buffer;
    void *result;
    s32 pad_20[4];
} Packet;

extern Client D_00430C40;
extern Packet D_00430CC0;
extern u8 D_00431140[];
extern u8 D_00432200[];
extern s32 D_003A634C;
extern s32 D_003A6348;

s32 PollSema(s32);
s32 SignalSema(s32);
void sceSifWriteBackDCache(void *, s32);
void func_0011A318(void *);

s32 func_0011A3C8(s32 arg0, void *arg1, s32 arg2)
{
    if (D_00430C40.server == 0)
        return -100;
    if (PollSema(D_003A634C) < 0)
        return -200;
    D_00430CC0.file = arg0;
    D_00430CC0.buffer = arg1;
    D_00430CC0.size = arg2;
    D_00430CC0.result = D_00431140;
    sceSifWriteBackDCache(arg1, arg2);
    sceSifWriteBackDCache(D_00431140, 0xC0);
    if (sceSifCallRpc(&D_00430C40, 5, 1, &D_00430CC0, sizeof(Packet), D_00432200, 4, func_0011A318,
                      D_00431140) != 0) {
        SignalSema(D_003A634C);
        return -91;
    }
    D_003A6348 = 5;
    return 0;
}
