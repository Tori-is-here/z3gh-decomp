#include "am_mc.h"

/* One read ended: starts the next one until the whole file is in the buffer. */
void func_0031FFF0(s32 command, s32 result)
{
    if (result >= 0) {
        g_card_transferred += result;
        if (g_card_transferred < g_card_entry.size) {
            if (func_0011A3C8(g_card_file, g_card_buffer, g_card_entry.size) == 0) {
                g_card_status = CARD_STATUS_BUSY;
                g_card_result = 0;
                g_card_callback = func_0031FFF0;
            } else {
                g_card_status = CARD_STATUS_ERROR;
                g_card_next = 0;
            }
            return;
        }
        g_card_status = CARD_STATUS_DONE;
        g_card_result = g_card_transferred;
    } else {
        g_card_status = CARD_STATUS_ERROR;
        g_card_result = result;
    }
    if (g_card_status == CARD_STATUS_DONE && g_card_next != 0) {
        g_card_next(command, result);
    } else {
        g_card_next = 0;
        if (g_card_buffer != 0 && g_card_owns_buffer != 0)
            release_pool_block(g_card_buffer);
        g_card_buffer = 0;
    }
}
