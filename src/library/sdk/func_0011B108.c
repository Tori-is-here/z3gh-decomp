#include "common.h"

typedef struct Packet {
    s32 unknown_00;
    s32 unknown_04;
    s32 unknown_08;
    s32 unknown_0C;
    void *unknown_10;
    char name[1024];
} Packet;

typedef struct Client {
    u8 pad_00[0x24];
    s32 server;
    u8 pad_28[0x18];
} Client;

typedef struct Reply {
    u8 pad_00[0x20];
    char text[0x20];
} Reply;

void FlushCache_0010A4E0(s32);
s32 PollSema(s32);
s32 SignalSema(s32);
s32 sceSifCallRpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);
char *strncpy_00128990(char *, const char *, u32);

extern s32 D_003A6348;
extern s32 D_003A634C;
extern Client D_00430C40;
extern Reply D_00430C80;
extern Packet D_00430CF0;
extern s32 D_00432200[];

void func_00119E88(void *);

s32 func_0011B108(s32 arg0, s32 arg1, const char *arg2, const char *arg3)
{
    if (!D_00430C40.server)
        return -100;
    if (PollSema(D_003A634C) < 0)
        return -200;
    if (!arg2 || *arg2 == 0 || !arg3) {
        SignalSema(D_003A634C);
        return -210;
    }
    D_00430CF0.unknown_00 = arg0;
    D_00430CF0.unknown_04 = arg1;
    D_00430CF0.unknown_08 = 16;
    strncpy_00128990(D_00430CF0.name, arg2, 1023);
    D_00430CF0.name[1023] = 0;
    strncpy_00128990(D_00430C80.text, arg3, 32);
    D_00430C80.text[31] = 0;
    D_00430CF0.unknown_10 = &D_00430C80;
    FlushCache_0010A4E0(0);
    if (sceSifCallRpc(&D_00430C40, 14, 1, &D_00430CF0, 0x414, D_00432200, 4, func_00119E88, 0)) {
        SignalSema(D_003A634C);
        return -91;
    }
    D_003A6348 = 19;
    return 0;
}
