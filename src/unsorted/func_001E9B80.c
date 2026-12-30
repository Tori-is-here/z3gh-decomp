#include "m2c_prelude.h"

/* Warning: missing "jr $ra" in last block of func_001E9B80 (.L001E9240). */

s32 func_002398B0();
s32 lookup_animation_hyper_mode_mask();
extern void *D_00428160;

s32 func_001E9B80(void *arg0)
{
    if (*(((s8 *)arg0) + 0x1FF8) < 2) {
        return 0;
    }
    switch (*((s16 *)(((s8 *)D_00428160) + 0x7E2))) {
    case 4:
        if (lookup_animation_hyper_mode_mask() & 0x100000) {
            return 0;
        }
    block_8:
        return func_002398B0(arg0);

        break;

    default:
        goto block_8;
    }
}
