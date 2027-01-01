#include "common.h"

typedef struct Packet {
    s32 words[3];
    s32 unknown_0C;
    u8 pad_10[4];
    char name[1024];
} Packet;

typedef struct Client {
    u8 pad_00[0x24];
    s32 server;
} Client;

extern Packet D_00430CF0;
extern Client D_00430C40;
extern s32 D_003A634C;
extern s32 D_003A6348;
extern u8 D_00432200[];

s32 PollSema(s32);
s32 SignalSema(s32);
char *strncpy_00128990(char *, const char *, u32);
void func_00119E88(void);
s32 sceSifCallRpc(void *, u32, u32, void *, s32, void *, s32, void (*)(void), void *);

s32 func_0011A018(s32 arg0, s32 arg1, const char *arg2, s32 arg3)
{
    Packet *packet;

    if (D_00430C40.server == 0)
        return -100;
    if (PollSema(D_003A634C) < 0)
        return -200;
    if (arg2 == NULL || *arg2 == 0) {
        SignalSema(D_003A634C);
        return -210;
    }
    strncpy_00128990(D_00430CF0.name, arg2, 1023);
    packet = &D_00430CF0;
    packet->words[0] = arg0;
    packet->words[2] = arg3;
    packet->words[1] = arg1;
    packet->name[1023] = 0;
    if (sceSifCallRpc(&D_00430C40, 2, 1, packet, 0x414, D_00432200, 4, func_00119E88, NULL) != 0) {
        SignalSema(D_003A634C);
        return -91;
    }
    D_003A6348 = 2;
    return 0;
}
