#include "am_mc.h"

/* The card is there: lists the files. */
void func_00320220(s32 command, s32 result)
{
    CardInfo *info = &g_card_info[g_card_port][g_card_slot];

    if (info->type != CARD_TYPE_PS2) {
        g_card_status = CARD_STATUS_ERROR;
        g_card_next = 0;
        return;
    }
    if (info->formatted == 0) {
        g_card_status = CARD_STATUS_ERROR;
        g_card_next = 0;
        return;
    }
    if (result < -10) {
        g_card_status = CARD_STATUS_ERROR;
        g_card_next = 0;
        return;
    }
    if (func_0031F500(g_card_port, g_card_slot, g_card_path, g_card_list, g_card_list_count) < 0)
        g_card_status = CARD_STATUS_ERROR;
    g_card_next = 0;
}
