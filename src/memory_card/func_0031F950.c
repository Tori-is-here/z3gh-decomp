#include "am_mc.h"

/* Writes a whole file. */
s32 func_0031F950(s32 port, s32 slot, const char *path, void *buffer, s32 size)
{
    s32 result = func_0011A018(port, slot, path, 0x202);

    if (result == 0) {
        g_card_port = port;
        g_card_slot = slot;
        g_card_operation = CARD_OP_WRITE;
        g_card_step = CARD_OP_OPEN;
        g_card_status = CARD_STATUS_BUSY;
        g_card_result = 0;
        g_card_callback = func_0031FF70;
        g_card_next = func_00320630;
    } else {
        g_card_status = CARD_STATUS_ERROR;
        g_card_next = 0;
        return result;
    }
    strcpy_001283D8(g_card_path, path);
    if (g_card_buffer != 0 && g_card_owns_buffer != 0)
        release_pool_block(g_card_buffer);
    g_card_buffer = buffer;
    g_card_owns_buffer = 0;
    g_card_transferred = size;
    return result;
}
