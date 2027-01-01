#include "common.h"

typedef struct Packet {
    s32 words[4];
    void *data;
    char name[1024];
} Packet;

typedef struct Client {
    u8 pad_00[0x24];
    s32 server;
} Client;

extern Client D_00430C40;
extern Packet D_00430CF0;
extern s32 D_003A634C;
extern s32 D_003A6348;
extern u8 D_00432200[];

s32 sceSifWriteBackDCache(void *, s32);
s32 PollSema(s32);
s32 SignalSema(s32);
char *strncpy_00128990(char *, const char *, u32);
void func_00119E88(void);
s32 sceSifCallRpc(void *, u32, u32, void *, s32, void *, s32, void (*)(void), void *);

s32 func_0011A968(s32 arg0, s32 arg1, const char *arg2, s32 arg3, s32 arg4, void *arg5)
{
    if (D_00430C40.server == 0)
        return -100;
    if (PollSema(D_003A634C) < 0)
        return -200;
    if (arg2 == NULL || *arg2 == 0) {
        SignalSema(D_003A634C);
        return -210;
    }
    D_00430CF0.words[0] = arg0;
    D_00430CF0.words[1] = arg1;
    D_00430CF0.words[2] = arg3;
    D_00430CF0.words[3] = arg4;
    D_00430CF0.data = arg5;
    strncpy_00128990(D_00430CF0.name, arg2, 1023);
    D_00430CF0.name[1023] = 0;
    if (arg4 >= 0)
        sceSifWriteBackDCache(arg5, arg4 * 64);
    if (sceSifCallRpc(&D_00430C40, 13, 1, &D_00430CF0, 0x414, D_00432200, 4, func_00119E88, NULL) != 0) {
        SignalSema(D_003A634C);
        return -91;
    }
    D_003A6348 = 13;
    return 0;
}
