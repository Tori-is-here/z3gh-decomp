#include "am_mc.h"

/* The file has been written: closes it. */
void func_003206B0(s32 command, s32 result)
{
    if (func_0011A178(g_card_file) == 0) {
        g_card_operation = CARD_OP_WRITE;
        g_card_step = CARD_OP_CLOSE;
        g_card_status = CARD_STATUS_BUSY;
        g_card_result = 0;
        g_card_callback = func_003201A0;
    } else {
        g_card_status = CARD_STATUS_ERROR;
    }
    g_card_next = 0;
}
