#include "m2c_prelude.h"
#include "mode_exit.h"

typedef void (*ModeCallback)(void *);

extern s32 global_flag_004281E8, g_fade_ready_004281EC, g_mode_runtime_reset_word_004281F0, D_004281F4;
extern s8 D_0046A5B0[];
void handle_mode_0x06_transition(void *task_context);
void retire_tcb_record(void *);
extern void *D_0042820C;

void finish_mode_0x06_request(void *task_context)
{
    if (!leave_mode_if_requested() && global_flag_004281E8 != 0) {
        global_flag_004281E8 = 0;
        g_fade_ready_004281EC = 0;
        D_0046A5B0[0] = g_mode_runtime_reset_word_004281F0;
        g_mode_runtime_reset_word_004281F0 = D_004281F4;
        D_004281F4 = -1;
        *((ModeCallback *)(((u8 *)task_context) + 0x1C)) =
            (handle_mode_0x06_transition == 0) ? (0) : (handle_mode_0x06_transition);
        if (D_0042820C != 0)
            retire_tcb_record(D_0042820C);
        D_0042820C = 0;
    }
}
