#include "m2c_prelude.h"
#include "mode_exit.h"

typedef struct ModeTask ModeTask;
typedef void (*ModeCallback)(ModeTask *);
struct ModeTask {
    u8 prefix[0x1C];
    ModeCallback callback;
};

extern s32 global_flag_004281E8, g_fade_ready_004281EC, g_mode_runtime_reset_word_004281F0, D_004281F4;
extern s8 D_0046A5B0[];
void follow_mode_0x02_request(ModeTask *);
void func_002F23A0(void);

void finish_game_mode_dispatch_after_001F1810(ModeTask *task)
{
    if (!leave_mode_if_requested() && global_flag_004281E8 != 0) {
        global_flag_004281E8 = 0;
        g_fade_ready_004281EC = 0;
        D_0046A5B0[0] = g_mode_runtime_reset_word_004281F0;
        g_mode_runtime_reset_word_004281F0 = D_004281F4;
        D_004281F4 = -1;
        task->callback = (follow_mode_0x02_request == 0) ? (0) : (follow_mode_0x02_request);
        func_002F23A0();
    }
}
