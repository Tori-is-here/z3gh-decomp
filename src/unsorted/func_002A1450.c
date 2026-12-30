#include "m2c_prelude.h"

u8 * allocate_pool_block();
M2C_UNK memset_00125858();
s32 queue_file_read_by_id();
M2C_UNK release_pool_block();
extern M2C_UNK D_004231C0[];
extern u8 *g_mode_reset_word_00428464;

void func_002A1450(s32 arg0)
{
    if (g_mode_reset_word_00428464 != 0) {
        release_pool_block(g_mode_reset_word_00428464);
    }
    g_mode_reset_word_00428464 = allocate_pool_block(0x1C8, 0, D_004231C0, 0x5C);
    memset_00125858(g_mode_reset_word_00428464, 0, 0x1C8);
    *(g_mode_reset_word_00428464 + 0x19C) = arg0;
    *(g_mode_reset_word_00428464 + 0x1B1) = 0;
    *(g_mode_reset_word_00428464 + 0x19D) = 0;
    *(g_mode_reset_word_00428464 + 0x19F) = 1;
    switch (arg0) {
    case 0:

    case 2:
        *((s32 *)g_mode_reset_word_00428464) = queue_file_read_by_id(0x107AB, 0, 1);
        *((s32 *)(g_mode_reset_word_00428464 + 4)) = queue_file_read_by_id(0x107AC, 0, 1);
        break;

    case 1:
        *((s32 *)g_mode_reset_word_00428464) = queue_file_read_by_id(0x107AD, 0, 1);
        *((s32 *)(g_mode_reset_word_00428464 + 4)) = queue_file_read_by_id(0x107AE, 0, 1);
        break;
    }

    *((s32 *)(g_mode_reset_word_00428464 + 8)) = queue_file_read_by_id(0x107AF, 0, 1);
    *((s32 *)(g_mode_reset_word_00428464 + 0xC)) = queue_file_read_by_id(0x107B0, 0, 1);
}
