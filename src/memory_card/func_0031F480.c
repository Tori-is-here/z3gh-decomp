#include "am_mc.h"

/* Formats a card. */
s32 func_0031F480(s32 port, s32 slot)
{
    s32 result = func_0011AC88(port, slot);

    if (result == 0) {
        g_card_port = port;
        g_card_slot = slot;
        g_card_operation = CARD_OP_FORMAT;
        g_card_step = CARD_OP_FORMAT;
        g_card_status = CARD_STATUS_BUSY;
        g_card_result = 0;
        g_card_callback = func_0031FD70;
    }
    return result;
}
