#include "m2c_prelude.h"
extern u32 D_00427F0C;
extern u32 *D_00427EA8;
s32 enqueue_dma_transfer(u32, u32, u32, u32, u64, u32, u32, u32);

void flush_pending_render_dma_chain(void)
{
    u32 *tag;
    if (D_00427F0C != 0) {
        tag = D_00427EA8;
        tag[0] = 0x60000000u;
        tag[1] = 0;
        tag[2] = 0;
        tag[3] = 0;
        tag += 4;
        D_00427EA8 = tag;
        enqueue_dma_transfer(0, 1, 1, 1, (u64)D_00427F0C & 0x0fffffffULL, 0, 0, 0);
        D_00427F0C = 0;
    }
}
