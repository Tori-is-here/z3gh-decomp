#include "m2c_prelude.h"

extern u8 *g_mode_reset_word_004284C8;

void func_002BC210(s32 arg0)
{
    u8 *slot = g_mode_reset_word_004284C8 + (arg0 >> 1) * 0x1CC + 0x44;
    if (*((s32 *)(slot + 0xC)) == 4) {
        *((s32 *)(slot + 0xC)) = 5;
    }
}
