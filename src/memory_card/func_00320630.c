#include "am_mc.h"

/* The file is open: writes it. */
void func_00320630(s32 command, s32 result)
{
    if (func_0011A4E0(g_card_file, g_card_buffer, g_card_transferred) == 0) {
        g_card_operation = CARD_OP_WRITE;
        g_card_step = CARD_OP_WRITE;
        g_card_status = CARD_STATUS_BUSY;
        g_card_result = 0;
        g_card_callback = func_00320120;
        g_card_next = func_003206B0;
    } else {
        g_card_status = CARD_STATUS_ERROR;
        g_card_next = 0;
    }
}
