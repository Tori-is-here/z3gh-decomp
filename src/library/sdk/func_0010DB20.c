#include "common.h"

static __inline__ void *change_gp(void *gp)
{
    void *old;

    __asm__ volatile("move %0, $28\n\tmove $28, %1" : "=&r"(old) : "r"(gp) : "memory");
    return old;
}

typedef struct Client {
    void *packet;
    s32 unknown_04;
    s32 sema;
    u8 pad_0C[8];
    s32 unknown_14;
    void *gp;
    s32 (*function)(s32);
    s32 argument;
    s32 server;
} Client;

typedef struct Packet {
    u8 pad_00[0x1C];
    Client *client;
    u32 number;
    s32 server;
    s32 unknown_28;
} Packet;

s32 iSignalSema(s32);
void _sceRpcFreePacket(void *);

void func_0010DB20(Packet *arg0)
{
    Client *client;
    switch (arg0->number) {
    case 0x8000000A:
        client = arg0->client;
        if (client->function != NULL) {
            void *old = change_gp(client->gp);
            client->function(client->argument);
            change_gp(old);
            client = arg0->client;
        }
        break;
    case 0x80000009:
        client = arg0->client;
        client->server = arg0->server;
        client->unknown_14 = arg0->unknown_28;
        break;
    case 0x8000000B:
    default:
        client = arg0->client;
        break;
    }
    if (client->sema >= 0)
        iSignalSema(client->sema);
    _sceRpcFreePacket(client->packet);
    client->packet = NULL;
}
