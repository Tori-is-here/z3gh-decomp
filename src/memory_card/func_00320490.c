#include "am_mc.h"

extern const char D_00427858[]; /* "amMc.c" */

/* The file is open: starts reading it. */
void func_00320490(s32 command, s32 result)
{
    if (g_card_buffer == 0) {
        g_card_buffer = allocate_pool_block(g_card_entry.size, 0, D_00427858, 2034);
        if (g_card_buffer == 0) {
            g_card_status = CARD_STATUS_ERROR;
            g_card_next = 0;
            return;
        }
    }
    if (func_0011A3C8(g_card_file, g_card_buffer, g_card_entry.size) == 0) {
        g_card_transferred = 0;
        g_card_operation = CARD_OP_READ;
        g_card_step = CARD_OP_READ;
        g_card_status = CARD_STATUS_BUSY;
        g_card_result = 0;
        g_card_callback = func_0031FFF0;
        g_card_next = func_00320590;
    } else {
        g_card_status = CARD_STATUS_ERROR;
        g_card_next = 0;
        if (g_card_buffer != 0 && g_card_owns_buffer != 0)
            release_pool_block(g_card_buffer);
        g_card_buffer = 0;
    }
}
