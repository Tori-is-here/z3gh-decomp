#include "am_mc.h"

/* Asks for the type, the free space and the format of the card in a slot. */
s32 func_0031F3C0(s32 port, s32 slot, s32 mode)
{
    CardInfo *info = &g_card_info[port][slot];
    s32 result = func_0011A778(port, slot, &info->type, &info->free, &info->formatted);

    if (result == 0) {
        g_card_port = port;
        g_card_slot = slot;
        g_card_operation = CARD_OP_GET_INFO;
        g_card_step = CARD_OP_GET_INFO;
        g_card_status = CARD_STATUS_BUSY;
        g_card_result = 0;
        g_card_info_retries = 0;
        g_card_info_poll = 0;
        g_card_info_mode = mode;
        g_card_callback = func_0031FA80;
    }
    return result;
}
