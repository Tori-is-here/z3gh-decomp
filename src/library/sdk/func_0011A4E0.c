#include "common.h"

typedef struct Client {
    u8 pad_00[0x24];
    s32 server;
} Client;

extern Client D_00430C40;
extern s32 D_003A634C;
extern s32 D_003A6348;
extern s32 D_00432200[];

s32 FlushCache_0010A4E0(s32);
s32 PollSema(s32);
s32 SignalSema(s32);
void func_00119E88(void);
s32 sceSifCallRpc(void *, u32, u32, void *, s32, void *, s32, void (*)(void), void *);

typedef struct Packet {
    s32 command;
    u8 pad_04[8];
    s32 tail;
    s32 unknown_10;
    s32 head;
    u8 *body;
    u8 pad_1C[4];
    u8 bytes[16];
} Packet;

extern Packet D_00430CC0;

s32 func_0011A4E0(s32 arg0, u8 *arg1, s32 arg2)
{
    u32 i;
    s32 head;

    if (D_00430C40.server == 0)
        return -100;
    if (PollSema(D_003A634C) < 0)
        return -200;
    D_00430CC0.command = arg0;
    if (arg2 < 17) {
        D_00430CC0.head = arg2;
        D_00430CC0.tail = 0;
        D_00430CC0.body = 0;
    } else {
        head = (((u32)arg1 - 1) & 0xFFFFFFF0) + 16 - (u32)arg1;
        D_00430CC0.head = head;
        D_00430CC0.tail = arg2 - head;
        D_00430CC0.body = arg1 + head;
    }
    for (i = 0; i < D_00430CC0.head; i++)
        D_00430CC0.bytes[i] = arg1[i];
    FlushCache_0010A4E0(0);
    if (sceSifCallRpc(&D_00430C40, 6, 1, &D_00430CC0, 48, D_00432200, 4, func_00119E88, 0) != 0) {
        SignalSema(D_003A634C);
        return -91;
    }
    D_003A6348 = 6;
    return 0;
}
