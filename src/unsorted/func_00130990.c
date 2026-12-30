#include "m2c_prelude.h"
extern void wait_for_dma_queue_idle(s32);
extern s32 wait_or_read_vif1_gif_busy_flags(s32, s32);
void func_00130990(void)
{
    wait_for_dma_queue_idle(0);
    wait_or_read_vif1_gif_busy_flags(0, 0);
    *(volatile u64 *)0x12001040 = 0;
    *(volatile u32 *)0x10003C00 &= 0xFF7FFFFF;
    asm { sync.l }
    wait_or_read_vif1_gif_busy_flags(0, 0);
}
