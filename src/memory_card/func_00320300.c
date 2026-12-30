#include "am_mc.h"

/* The file is known: opens it for reading if it fits in the buffer. */
void func_00320300(s32 command, s32 result)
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
    if (g_card_entry.attributes & 0x20) {
        g_card_status = CARD_STATUS_ERROR;
        g_card_next = 0;
        return;
    }
    if (g_card_buffer != 0 && (g_card_buffer_size < g_card_entry.size || g_card_entry.size == 0)) {
        g_card_status = CARD_STATUS_ERROR;
        g_card_next = 0;
        return;
    }
    if (func_0011A018(g_card_port, g_card_slot, g_card_path, 1) == 0) {
        g_card_operation = CARD_OP_READ;
        g_card_step = CARD_OP_OPEN;
        g_card_status = CARD_STATUS_BUSY;
        g_card_result = 0;
        g_card_callback = func_0031FF70;
        g_card_next = func_00320490;
    } else {
        g_card_status = CARD_STATUS_ERROR;
        g_card_next = 0;
    }
}
