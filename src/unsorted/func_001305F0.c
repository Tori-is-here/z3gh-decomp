#include "m2c_prelude.h"

M2C_UNK wait_or_read_vif1_gif_busy_flags();
M2C_UNK wait_for_dma_queue_idle();

void func_001305F0(void) {
    wait_for_dma_queue_idle(0);
    wait_or_read_vif1_gif_busy_flags(0, 0);
}
