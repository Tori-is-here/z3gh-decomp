#include "m2c_prelude.h"
#include "mode_exit.h"

M2C_UNK func_0029F320();
extern s32 g_fade_ready_004281EC;
extern s32 g_mode_runtime_reset_word_004281F0;
extern void finish_mode_0x08_request();

void dispatch_mode_0x08_from_mode_0x0a_followup(u8 *arg0)
{
    M2C_UNK *var_v1_2;
    if (!leave_mode_if_requested() && g_fade_ready_004281EC != 0) {
        if (&finish_mode_0x08_request == 0) {
            var_v1_2 = 0;
        } else {
            var_v1_2 = &finish_mode_0x08_request;
        }
        *((M2C_UNK **)(arg0 + 0x1C)) = var_v1_2;
        switch (g_mode_runtime_reset_word_004281F0) {
        case 8:
            *D_0046A624 = 1;
            func_0029F320(g_mode_runtime_reset_word_004281F0);
            break;
        }
    }
}
