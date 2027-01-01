#include "common.h"

typedef struct Packet {
    u8 pad_00[0x14];
    struct Packet *packet;
    s32 unknown_18;
    void *client;
    s32 number;
} Packet;

typedef struct Client {
    Packet *packet;
    s32 unknown_04;
    s32 sema;
    s32 unknown_0C;
    s32 unknown_10;
    u8 pad_14[0x10];
    s32 server;
} Client;

typedef struct Semaphore {
    s32 count;
    s32 max;
    s32 initial;
    s32 waiting;
    s32 attribute;
    const char *option;
} Semaphore;

extern u8 D_0042B040[];
extern const char D_00414C38[];

Packet *_sceRpcGetPacket(void *);
s32 CreateSema(Semaphore *);
void _sceRpcFreePacket(Packet *);
s32 sceSifSendCmd(u32, void *, s32, void *, void *, s32);
s32 DeleteSema(s32);
s32 WaitSema(s32);

s32 sceSifBindRpc(Client *arg0, s32 arg1, s32 arg2)
{
    Semaphore sema;
    Packet *packet;

    arg0->unknown_10 = 0;
    arg0->server = 0;
    packet = _sceRpcGetPacket(D_0042B040);
    if (packet == NULL)
        return -1;
    arg0->packet = packet;
    arg0->unknown_04 = packet->unknown_18;
    packet->packet = packet;
    packet->client = arg0;
    packet->number = arg1;
    if (!(arg2 & 1)) {
        sema.max = 1;
        sema.initial = 0;
        sema.option = D_00414C38;
        arg0->sema = CreateSema(&sema);
        if (arg0->sema < 0) {
            _sceRpcFreePacket(packet);
            return -3;
        }
        if (sceSifSendCmd(0x80000009, packet, 64, NULL, NULL, 0) == 0) {
            _sceRpcFreePacket(packet);
            DeleteSema(arg0->sema);
            return -2;
        }
        WaitSema(arg0->sema);
        DeleteSema(arg0->sema);
        return 0;
    }
    arg0->sema = -1;
    if (sceSifSendCmd(0x80000009, packet, 64, NULL, NULL, 0) == 0) {
        _sceRpcFreePacket(packet);
        return -2;
    }
    return 0;
}
