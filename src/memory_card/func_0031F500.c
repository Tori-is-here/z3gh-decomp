#include "am_mc.h"

/* Lists the files that match a path. */
s32 func_0031F500(s32 port, s32 slot, const char *path, void *table, s32 count)
{
    s32 result = func_0011A968(port, slot, path, 0, count, table);

    if (result == 0) {
        g_card_port = port;
        g_card_slot = slot;
        g_card_operation = CARD_OP_GET_DIR;
        g_card_step = CARD_OP_GET_DIR;
        g_card_status = CARD_STATUS_BUSY;
        g_card_result = 0;
        g_card_callback = func_0031FDF0;
    }
    return result;
}
