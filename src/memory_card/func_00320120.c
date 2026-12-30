#include "am_mc.h"

/* End of writing a file. The result is the number of bytes. */
void func_00320120(s32 command, s32 result)
{
    if (result == g_card_transferred) {
        g_card_status = CARD_STATUS_DONE;
    } else {
        g_card_status = CARD_STATUS_ERROR;
    }
    g_card_result = result;
    if (g_card_status == CARD_STATUS_DONE && g_card_next != 0)
        g_card_next(command, result);
    else
        g_card_next = 0;
}
