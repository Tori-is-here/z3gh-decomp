#include "m2c_prelude.h"

extern s32 g_mode_reset_word_004284C8;

s32 func_002BC250(s32 arg0)
{
    if (g_mode_reset_word_004284C8 != 0) {
        s32 offset = (arg0 >> 1) * 0x1CC;
        offset += (s32)g_mode_reset_word_004284C8;
        return *((s32 *)(offset + 0x50));
    }
    return 9;
}
