#include "am_mc.h"

/* The file has been read: closes it. */
void func_00320590(s32 command, s32 result)
{
    if (func_0011A178(g_card_file) == 0) {
        g_card_operation = CARD_OP_READ;
        g_card_step = CARD_OP_CLOSE;
        g_card_status = CARD_STATUS_BUSY;
        g_card_result = 0;
        g_card_callback = func_003201A0;
    } else {
        g_card_status = CARD_STATUS_ERROR;
        if (g_card_buffer != 0 && g_card_owns_buffer != 0)
            release_pool_block(g_card_buffer);
        g_card_buffer = 0;
    }
    g_card_next = 0;
}
