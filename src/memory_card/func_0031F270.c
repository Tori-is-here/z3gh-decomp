#include "am_mc.h"

extern const char D_00427840[]; /* "MC: sceMcInit error\n" */

/* Starts the memory card library and clears the service's state. */
void func_0031F270(void)
{
    s32 i;

    if (func_00119C08() != 0) {
        printf_00126A60(D_00427840);
        g_card_service_state = 0;
    } else {
        g_card_service_state = 2;
        for (i = 0; i < 2; i++)
            g_card_port_slots[i] = 4;
        g_card_port = 0;
        g_card_slot = 0;
        g_card_operation = 0;
        g_card_step = 0;
        g_card_status = 0;
        g_card_result = 0;
        g_card_next = 0;
        g_card_buffer = 0;
        g_card_info_retries = 0;
        g_card_info_poll = 0;
        g_card_info_mode = 1;
        memset(g_card_info, 0, sizeof(g_card_info));
    }
}
