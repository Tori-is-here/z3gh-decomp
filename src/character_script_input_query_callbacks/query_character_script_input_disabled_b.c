#include "m2c_prelude.h"

extern u8 *D_00428160;

s32 query_character_script_input_disabled_b(u8 *arg0)
{
    if (*((s16 *)(D_00428160 + 0x8984)) != 0) {
        switch (*((s16 *)(arg0 + 0x1AD0))) {
        case 0:
            break;

        default:
            goto block_3;
        }
    }
    return 0;
block_3:
    return 0;
}
