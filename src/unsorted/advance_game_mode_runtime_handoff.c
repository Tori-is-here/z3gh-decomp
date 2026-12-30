#include "m2c_prelude.h"
#include "mode_exit.h"

M2C_UNK func_0026B0C0();
extern s32 global_flag_004281E8;
extern s32 g_fade_ready_004281EC;
extern s32 D_004281F0;
extern s32 D_004281F4;
extern s8 D_0046A5B0[];
extern s8 D_0046A5B1[];
extern void handle_mode_0x04_transition();
extern void handle_mode_0x06_transition();
extern void handle_mode_0x0e_transition();
extern void handle_mode_0x10_transition();
extern void handle_mode_0x13_transition();
extern void handle_mode_0x16_transition();
extern void handle_mode_0x17_transition();
extern void handle_mode_0x1c_transition();

void advance_game_mode_runtime_handoff(u8 *arg0)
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
            *D_0046A5B1 = 1;
            callback = (&handle_mode_0x06_transition == 0) ? (0) : (&handle_mode_0x06_transition);
            *((void **)(arg0 + 0x1C)) = callback;
            break;

        case 16:
            *D_0046A5B1 = 3;
            callback = (&handle_mode_0x10_transition == 0) ? (0) : (&handle_mode_0x10_transition);
            *((void **)(arg0 + 0x1C)) = callback;
            break;

        case 19:
            callback = (&handle_mode_0x13_transition == 0) ? (0) : (&handle_mode_0x13_transition);
            *((void **)(arg0 + 0x1C)) = callback;
            break;

        case 28:
            callback = (&handle_mode_0x1c_transition == 0) ? (0) : (&handle_mode_0x1c_transition);
            *((void **)(arg0 + 0x1C)) = callback;
            break;

        case 22:
            callback = (&handle_mode_0x16_transition == 0) ? (0) : (&handle_mode_0x16_transition);
            *((void **)(arg0 + 0x1C)) = callback;
            break;

        case 4:
            callback = (&handle_mode_0x04_transition == 0) ? (0) : (&handle_mode_0x04_transition);
            *((void **)(arg0 + 0x1C)) = callback;
            break;

        case 14:
            *D_0046A5B1 = 2;
            callback = (&handle_mode_0x0e_transition == 0) ? (0) : (&handle_mode_0x0e_transition);
            *((void **)(arg0 + 0x1C)) = callback;
            break;

        case 23:
            *D_0046A5B1 = 6;
            callback = (&handle_mode_0x17_transition == 0) ? (0) : (&handle_mode_0x17_transition);
            *((void **)(arg0 + 0x1C)) = callback;
            break;
        }

        func_0026B0C0();
    }
}
