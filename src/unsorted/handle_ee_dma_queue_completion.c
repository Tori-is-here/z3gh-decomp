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
extern s32 D_00428130[2];
extern s8 D_00436040[], D_00436050[];
extern volatile u32 *D_003A7100[];
extern s32 start_queued_dma_transfer(s32, s32);
s32 handle_ee_dma_queue_completion(s32 channel, s32 queue_id)
{
    *(volatile u32 *)0x1000E010;
    *D_003A7100[channel];
    if (D_00428130[queue_id] >= 0) {
        if (D_00436040[channel] == queue_id) {
            D_00428130[queue_id] = -1;
            D_00436040[channel] = -1;
            if (start_queued_dma_transfer(queue_id, channel) != -1) {
                D_00436050[channel] = queue_id;
            } else {
                EeDmaQueueState *state = &D_00436080[queue_id];

                if (state->queued_count > 0) {
                    channel = D_00427F90[queue_id][state->read_index].channel;
                    if (D_00436040[channel] == -1) {
                        if (start_queued_dma_transfer(queue_id, channel) != -1)
                            D_00436040[channel] = queue_id;
                    }
                }
            }
        }
    } else if (start_queued_dma_transfer(queue_id, channel) != -1) {
        D_00436050[channel] = queue_id;
    }
    asm {
        sync.l
        ei
    }
    return 0;
}
