#include "am_mc.h"

/* End of listing files. The result is their number. */
void func_0031FDF0(s32 command, s32 result)
{
    if (result >= 0) {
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
