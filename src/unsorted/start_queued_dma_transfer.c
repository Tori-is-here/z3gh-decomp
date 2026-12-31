#include "m2c_prelude.h"

typedef struct EeDmaQueueState {
    u16 interrupt_registration_flags;
    u16 unknown_02;
    s16 queued_count;
    s16 read_index;
    s16 write_index;
    s16 submitted_count;
} EeDmaQueueState;
typedef struct EeDmaTransfer {
    s32 channel;
    u32 chcr;
    u32 tadr;
    u32 madr;
    u32 qwc;
    u32 channel_register_0x80;
} EeDmaTransfer;
extern EeDmaQueueState D_00436080[];
extern EeDmaTransfer *D_00427F90[2];
extern s32 D_00427F8C;
extern s32 D_00428130[2];
extern s8 D_00436050[];
extern volatile u32 *D_003A70D0[];

s32 start_queued_dma_transfer(s32 queue_id, s32 channel)
{
    EeDmaQueueState *state = &D_00436080[queue_id];
    EeDmaTransfer *transfer = &D_00427F90[queue_id][state->read_index];
    volatile u32 *registers;

    if (state->queued_count <= 0)
        return -1;
    if (D_00428130[queue_id] >= 0)
        return -1;
    if (transfer->channel != channel)
        return -1;
    if (D_00436050[channel] != -1)
        return -1;
    registers = D_003A70D0[channel];
    registers[4] = transfer->madr;
    registers[8] = transfer->qwc;
    registers[12] = transfer->tadr;
    registers[32] = transfer->channel_register_0x80;
    *(volatile u32 *)0x1000E010 = 1 << channel;
    asm volatile { sync }
    registers[0] = (registers[0] & 0xFFFF0000) | transfer->chcr;
    asm volatile { sync }
    D_00428130[queue_id] = 1;
    state->read_index = (state->read_index + 1) & (D_00427F8C - 1);
    state->queued_count--;
    return channel;
}
