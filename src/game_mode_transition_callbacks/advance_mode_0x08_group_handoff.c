#include "m2c_prelude.h"
#include "mode_exit.h"

/* Warning: missing "jr $ra" in last block of advance_mode_0x08_group_handoff (.L001EDEB8). */

M2C_UNK func_002F6AB0();
extern s32 global_flag_004281E8;
extern s32 g_fade_ready_004281EC;
extern s32 D_004281F0;
extern s32 D_004281F4;
extern s8 D_0046A5B0[];
extern void follow_mode_0x08_request();
extern void handle_mode_0x06_transition();

void advance_mode_0x08_group_handoff(u8 *arg0)
{
    M2C_UNK *var_v0;
    if (!leave_mode_if_requested() && global_flag_004281E8 != 0) {
        global_flag_004281E8 = 0;
        g_fade_ready_004281EC = 0;
        D_0046A5B0[0] = D_004281F0;
        D_004281F0 = D_004281F4;
        D_004281F4 = -1;
        switch (*D_0046A5B0) {
        case 6:
            var_v0 = (&handle_mode_0x06_transition == 0) ? ((void *)0) : (&handle_mode_0x06_transition);
            *((M2C_UNK **)(arg0 + 0x1C)) = var_v0;
            break;

        case 8:
            var_v0 = (&follow_mode_0x08_request == 0) ? ((void *)0) : (&follow_mode_0x08_request);
            *((M2C_UNK **)(arg0 + 0x1C)) = var_v0;
            break;
        }

        func_002F6AB0();
    }
}
