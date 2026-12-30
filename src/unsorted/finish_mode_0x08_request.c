#include "m2c_prelude.h"
#include "mode_exit.h"

M2C_UNK func_002F6F40();
extern s32 global_flag_004281E8;
extern s32 g_fade_ready_004281EC;
extern s32 g_mode_runtime_reset_word_004281F0;
extern s32 D_004281F4;
extern s8 D_0046A5B0[];
extern void follow_mode_0x08_request();

void finish_mode_0x08_request(u8 *arg0)
{
    if (!leave_mode_if_requested() && global_flag_004281E8 != 0) {
        global_flag_004281E8 = 0;
        g_fade_ready_004281EC = 0;
        *D_0046A5B0 = g_mode_runtime_reset_word_004281F0;
        g_mode_runtime_reset_word_004281F0 = D_004281F4;
        D_004281F4 = -1;
        switch (*D_0046A5B0) {
            if (arg0 != NULL) {
            case 8:
                M2C_FIELD(arg0, M2C_UNK **, 0x1C) =
                    (&follow_mode_0x08_request == 0) ? ((void *)0) : (&follow_mode_0x08_request);

                break;
            }
        }

        func_002F6F40();
    }
}
