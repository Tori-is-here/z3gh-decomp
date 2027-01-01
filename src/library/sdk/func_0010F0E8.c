#include "common.h"

typedef struct Iob {
    s32 handle;
    s32 flags;
    s32 unknown_08;
    s32 unknown_0C;
} Iob;

typedef struct Client {
    u8 unknown_00[0x24];
    void *server;
    u8 unknown_28[0];
} Client;

typedef struct Setup {
    void *first;
    void *second;
} Setup;

typedef struct Value {
    u32 value;
} __attribute__((packed)) Value;

typedef struct Handler {
    s32 first;
    void *second;
} Handler;

extern s32 D_003A30BC;
extern s32 D_003A30C0;
extern s32 D_003A30C8;
extern Setup D_0042B080;
extern u8 D_0042BD00[];
extern u8 D_0042BD40[];
extern Iob D_0042C5C0[32];
extern Client D_0042C7C0;
extern u8 D_0042C7E8[];
extern u8 D_0042C800[];
extern Handler D_0042C840;

s32 sceSifInitRpc(u32);
s32 disable_interrupts(void);
s32 enable_interrupts(void);
void func_0010D3A8(u32, void *, void *);
void func_0010EBB0(void);
void func_0010F0A0(void);
s32 sceSifBindRpc(Client *, u32, s32);
void _sceFsIobSemaMK(void);
s32 WaitSema(s32);
s32 SignalSema(s32);
s32 func_0010EA50(void *, s32, s32, void *, s32, void *, s32, void *, void *, s32);

s32 func_0010F0E8(void)
{
    s32 version;
    s32 i;
    s32 enabled;
    Iob *iob;
    Handler *handler = &D_0042C840;

    sceSifInitRpc(0);
    handler->first = 0;
    handler->second = 0;
    enabled = disable_interrupts();
    func_0010D3A8(0x80000011, func_0010EBB0, D_0042C800);
    func_0010D3A8(0x80000013, func_0010F0A0, handler);
    if (enabled != 0)
        enable_interrupts();
    for (;;) {
        if (sceSifBindRpc(&D_0042C7C0, 0x80000001, 0) < 0)
            return -22;
        if (D_0042C7C0.server != 0)
            break;
        i = 0x100000;
        do {
            i--;
        } while (i != -1);
    }
    _sceFsIobSemaMK();
    WaitSema(D_003A30C8);
    for (iob = D_0042C5C0; iob < D_0042C5C0 + 32; iob++)
        iob->flags = 0;
    SignalSema(D_003A30C8);
    D_0042B080.first = D_0042BD40;
    D_0042B080.second = D_0042BD40 + 0x440;
    if (func_0010EA50(&D_0042C7C0, 255, 0, &D_0042B080, 8, D_0042BD00, 8, 0, 0, 0) < 0)
        return 0xFFFEFFFF;
    memcpy(D_0042C7E8, (void *)((u32)D_0042BD00 | 0x20000000), 4);
    memcpy(&version, (void *)((u32)(D_0042BD00 + 4) | 0x20000000), 4);
    D_003A30C0 = version == 2;
    D_003A30BC = 1;
    return 0;
}
