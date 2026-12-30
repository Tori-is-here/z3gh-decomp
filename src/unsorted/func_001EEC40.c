#include "m2c_prelude.h"
#include "mode_exit.h"

/* The runtime task's member at +0x1C has the dispatcher callback ABI. */
typedef void (*ModeCallback)(void *);

extern void func_0031B070(void);
extern void handle_mode_0x06_transition(void *task_context);
extern s32 global_flag_004281E8, g_fade_ready_004281EC, g_mode_runtime_reset_word_004281F0, D_004281F4;
extern s8 D_0046A5B0[];

void func_001EEC40(void *task_context)
{
    if (!leave_mode_if_requested() && global_flag_004281E8 != 0) {
        global_flag_004281E8 = 0;
        g_fade_ready_004281EC = 0;
        D_0046A5B0[0] = g_mode_runtime_reset_word_004281F0;
        g_mode_runtime_reset_word_004281F0 = D_004281F4;
        D_004281F4 = -1;
        *((ModeCallback *)(((u8 *)task_context) + 0x1C)) =
            (handle_mode_0x06_transition == 0) ? (0) : (handle_mode_0x06_transition);
        func_0031B070();
    }
}
