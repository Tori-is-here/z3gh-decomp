#include "am_mc.h"

/* Runs the callback of the running step once the library is done with it. */
void func_0031F340(void)
{
    s32 command;
    s32 result;

    if (g_card_status == CARD_STATUS_BUSY) {
        if (func_0011A658(1, &command, &result) == 1) {
            if (g_card_callback != 0) {
                g_card_callback(command, result);
            } else {
                g_card_status = CARD_STATUS_DONE;
                g_card_result = result;
            }
        }
    }
}
