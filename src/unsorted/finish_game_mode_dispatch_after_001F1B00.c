#include "m2c_prelude.h"
#include "mode_exit.h"
typedef struct Task Task;
typedef void (*TaskCallback)(Task *);
struct Task { u8 a[0x1c]; TaskCallback callback; };
extern s32 global_flag_004281E8,g_fade_ready_004281EC,g_mode_runtime_reset_word_004281F0,D_004281F4;
extern s8 D_0046A5B0[];
extern void continue_game_mode_dispatch_after_001F1A10(Task *);
extern void func_002F43D0(void);
void finish_game_mode_dispatch_after_001F1B00(Task *task)
{
    if (!leave_mode_if_requested() && global_flag_004281E8 != 0) {
        global_flag_004281E8 = 0;
        g_fade_ready_004281EC = 0;
        D_0046A5B0[0] = g_mode_runtime_reset_word_004281F0;
        g_mode_runtime_reset_word_004281F0 = D_004281F4;
        D_004281F4 = -1;
        task->callback = (continue_game_mode_dispatch_after_001F1A10 == 0)
                             ? (0)
                             : (continue_game_mode_dispatch_after_001F1A10);
        func_002F43D0();
    }
}
