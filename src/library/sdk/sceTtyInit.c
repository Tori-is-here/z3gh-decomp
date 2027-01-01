#include "common.h"

typedef struct Packet {
    u16 unknown_00;
    u16 unknown_02;
    u16 unknown_04;
    u8 unknown_06;
    volatile u8 unknown_07;
    u32 unknown_08;
} Packet;

typedef struct State {
    volatile s32 thread;
    volatile s32 unknown_04;
    s32 unknown_08;
    volatile s32 unknown_0C;
    Packet *packet;
    void *volatile buffer;
    s32 sema;
} State;

extern State D_00429210;
extern u8 D_00429240[];
extern u8 D_00429380[];

void func_0010A4E0(s32);
s32 func_0010B540(s32, void *, void *);
s32 func_0010B778(s32);
void func_0010B820(void);

s32 sceTtyInit(void)
{
    State *state = &D_00429210;
    Packet *packet;

    func_0010A4E0(0);
    state->thread = func_0010B540(528, state, func_0010B820);
    if (state->thread < 0)
        return 0;
    state->unknown_0C = 0;
    state->unknown_04 = 0;
    state->unknown_08 = 0;
    state->buffer = (void *)((u32)D_00429380 | 0x20000000);
    packet = (Packet *)((u32)D_00429240 | 0x20000000);
    state->packet = packet;
    packet->unknown_04 = 528;
    packet->unknown_06 = 'E';
    packet->unknown_07 = 'H';
    packet->unknown_02 = 0;
    packet->unknown_08 = 0;
    state->sema = func_0010B778(256);
    return 1;
}
