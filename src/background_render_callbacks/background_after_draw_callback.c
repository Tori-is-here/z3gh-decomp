#include "m2c_prelude.h"

M2C_UNK background_noop_hook_001F91F0();
extern void *D_00428160;
extern s32 D_004D27EC[4];

void background_after_draw_callback(void)
{
    if (M2C_FIELD(D_00428160, s8 *, 0x89b5) == 1) {
        return;
    }
    if (0 != (1 & D_004D27EC[0])) {
        background_noop_hook_001F91F0();
    }
}
