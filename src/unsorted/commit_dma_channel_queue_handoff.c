#include "m2c_prelude.h"
extern s8 D_00436040[], D_00436050[];
s32 commit_dma_channel_queue_handoff(s32 channel)
{
    D_00436040[channel] = D_00436050[channel];
    D_00436050[channel] = -1;
    asm {
        sync.l
        ei
    }
    return 0;
}
