#include "common.h"

s32 sceSifCallRpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);

typedef struct Client {
    u8 pad_00[0x24];
    s32 server;
} Client;

typedef struct Packet {
    s32 unknown_00;
    s32 unknown_04;
    s32 unknown_08;
    s32 pad_0C[2];
    char name[0x400];
} Packet;

extern Client D_00430C40;
extern Packet D_00430CF0;
extern u8 D_00432200[];
extern s32 D_003A634C;
extern s32 D_003A6348;

s32 PollSema(s32);
s32 SignalSema(s32);
char *strncpy_00128990(char *, const char *, u32);
void func_00119E88(void *);

s32 func_0011AD58(s32 arg0, s32 arg1, const char *arg2)
{
    if (D_00430C40.server == 0)
        return -100;
    if (PollSema(D_003A634C) < 0)
        return -200;
    if (arg2 == NULL || *arg2 == 0) {
        SignalSema(D_003A634C);
        return -210;
    }
    strncpy_00128990(D_00430CF0.name, arg2, 1023);
    D_00430CF0.name[1023] = 0;
    D_00430CF0.unknown_00 = arg0;
    D_00430CF0.unknown_04 = arg1;
    D_00430CF0.unknown_08 = 0;
    if (sceSifCallRpc(&D_00430C40, 0xF, 1, &D_00430CF0, sizeof(Packet), D_00432200, 4, func_00119E88, NULL) !=
        0) {
        SignalSema(D_003A634C);
        return -91;
    }
    D_003A6348 = 0xF;
    return 0;
}
