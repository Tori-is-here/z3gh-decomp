#include "am_mc.h"

/* End of the card check. The library is asked up to 20 times, until its answers agree. */
void func_0031FA80(s32 command, s32 result)
{
    CardInfo *info;
    s32 i;
    CardInfo *poll;
    s32 type;
    s32 free;
    s32 formatted;

    if (g_card_info[g_card_port][g_card_slot].type != CARD_TYPE_PS2)
        result = -11;
    info = &g_card_info[g_card_port][g_card_slot];
    info->result = result;
    if (g_card_info_mode != 0) {
        g_card_polls[g_card_info_poll].type = info->type;
        g_card_polls[g_card_info_poll].free = info->free;
        g_card_polls[g_card_info_poll].formatted = info->formatted;
        g_card_polls[g_card_info_poll].result = info->result;
        if (g_card_info_poll < CARD_POLL_COUNT - 1) {
again:
            if (func_0011A778(g_card_port, g_card_slot, &info->type, &info->free, &info->formatted) == 0) {
                g_card_info_poll++;
                g_card_operation = CARD_OP_GET_INFO;
                g_card_step = CARD_OP_GET_INFO;
                g_card_status = CARD_STATUS_BUSY;
                g_card_result = 0;
                g_card_callback = func_0031FA80;
                return;
            }
        }
        type = g_card_polls[1].type;
        free = g_card_polls[1].free;
        formatted = g_card_polls[1].formatted;
        result = g_card_polls[1].result;
        for (i = 2; i < CARD_POLL_COUNT; i++) {
            poll = &g_card_polls[i];
            if (poll->result != result || poll->type != type || poll->formatted != formatted || poll->free != free) {
                g_card_info_retries++;
                if (g_card_info_retries < 3) {
                    g_card_info_poll = 0;
                    goto again;
                }
                formatted = info->formatted;
                result = info->result;
                break;
            }
        }
        if (g_card_info_mode == 1 && result == 0) {
            if (g_card_polls[0].result == -1 || g_card_polls[0].result == -2) {
                if (formatted != 0)
                    result = -1;
                else
                    result = -2;
            }
            info->result = result;
        }
    }
    g_card_info_retries = 0;
    g_card_info_poll = 0;
    g_card_status = CARD_STATUS_DONE;
    g_card_result = result;
    if (result > -2 && g_card_next != 0)
        g_card_next(command, result);
    else
        g_card_next = 0;
}
