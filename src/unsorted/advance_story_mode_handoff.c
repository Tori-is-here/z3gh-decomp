#include "m2c_prelude.h"
#include "mode_exit.h"

M2C_UNK func_001B2EC0();
extern s32 global_flag_004281E8;
extern s32 g_fade_ready_004281EC;
extern s32 D_004281F0;
extern s32 D_004281F4;
extern s8 D_0046A5B0[];
extern void follow_mode_0x08_request();
extern void follow_mode_0x0a_request();
extern void follow_mode_0x0d_request();
extern void handle_mode_0x06_transition();

void advance_story_mode_handoff(u8 *arg0)
{
    void *callback;
    if (!leave_mode_if_requested() && global_flag_004281E8 != 0) {
        global_flag_004281E8 = 0;
        g_fade_ready_004281EC = 0;
        D_0046A5B0[0] = D_004281F0;
        D_004281F0 = D_004281F4;
        D_004281F4 = -1;
        switch (*D_0046A5B0) {
        case 6:
            callback = (&handle_mode_0x06_transition == 0) ? (0) : (&handle_mode_0x06_transition);
            *((void **)(arg0 + 0x1C)) = callback;
            break;

        case 8:
            callback = (&follow_mode_0x08_request == 0) ? (0) : (&follow_mode_0x08_request);
            *((void **)(arg0 + 0x1C)) = callback;
            break;

        case 13:
            callback = (&follow_mode_0x0d_request == 0) ? (0) : (&follow_mode_0x0d_request);
            *((void **)(arg0 + 0x1C)) = callback;
            break;

        case 10:
            callback = (&follow_mode_0x0a_request == 0) ? (0) : (&follow_mode_0x0a_request);
            *((void **)(arg0 + 0x1C)) = callback;
            break;
        }

        func_001B2EC0();
    }
}
