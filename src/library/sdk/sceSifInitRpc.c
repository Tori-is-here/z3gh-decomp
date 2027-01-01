#include "common.h"

typedef struct Rpc {
    s32 unknown_00;
    void *unknown_04;
    s32 unknown_08;
    s32 unknown_0C;
    s32 unknown_10;
    void *unknown_14;
    s32 unknown_18;
    void *unknown_1C;
    s32 unknown_20;
    s32 unknown_24;
} Rpc;

typedef struct Packet {
    s32 words[16];
} Packet;

extern s32 D_003A3030;
extern Packet D_00429840[];
extern u8 D_0042A040[];
extern u8 D_0042A840[];
extern Rpc D_0042B040;

s32 disable_interrupts(void);
s32 enable_interrupts(void);
void func_0010D0C0(void);
void func_0010D3A8(u32, void (*)(void), void *);
void func_0010DB20(void);
void func_0010DEF8(void);
void _request_call(void);
void func_0010DC30(void);
s32 sceSifGetReg(u32);
u32 sceSifSendCmd(u32, void *, s32, void *, void *, s32);
s32 sceSifGetSreg(s32);
void func_0010A660(u32, s32);

void sceSifInitRpc(void)
{
    disable_interrupts();
    if (D_003A3030 != 0) {
        enable_interrupts();
        return;
    }
    D_003A3030 = 1;
    enable_interrupts();
    func_0010D0C0();
    disable_interrupts();
    D_0042B040.unknown_08 = 32;
    D_0042B040.unknown_0C = 0;
    D_0042B040.unknown_10 = 0;
    D_0042B040.unknown_18 = 32;
    D_0042B040.unknown_04 = (void *)((u32)D_00429840 | 0x20000000);
    D_0042B040.unknown_14 = (void *)((u32)D_0042A040 | 0x20000000);
    D_0042B040.unknown_1C = (void *)((u32)D_0042A840 | 0x20000000);
    D_0042B040.unknown_24 = 0;
    D_0042B040.unknown_20 = 32;
    D_0042B040.unknown_00 = 1;
    func_0010D3A8(0x80000008, func_0010DB20, &D_0042B040);
    func_0010D3A8(0x80000009, func_0010DEF8, &D_0042B040);
    func_0010D3A8(0x8000000A, _request_call, &D_0042B040);
    func_0010D3A8(0x8000000C, func_0010DC30, &D_0042B040);
    enable_interrupts();
    if (sceSifGetReg(0x80000002) != 0)
        return;
    {
        Packet *packet = &D_00429840[1];
        packet->words[3] = 1;
        sceSifSendCmd(0x80000002, packet, 16, 0, 0, 0);
        while (sceSifGetSreg(0) == 0) {
        }
        func_0010A660(0x80000002, 1);
    }
}
