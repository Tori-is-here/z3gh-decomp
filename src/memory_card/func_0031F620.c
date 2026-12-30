#include "am_mc.h"

/* Makes a directory. */
s32 func_0031F620(s32 port, s32 slot, const char *path)
{
    s32 result = func_0011A140(port, slot, path);

    if (result == 0) {
        g_card_port = port;
        g_card_slot = slot;
        g_card_operation = CARD_OP_MKDIR;
        g_card_step = CARD_OP_MKDIR;
        g_card_status = CARD_STATUS_BUSY;
        g_card_result = 0;
        g_card_callback = func_0031FE70;
    }
    return result;
}
