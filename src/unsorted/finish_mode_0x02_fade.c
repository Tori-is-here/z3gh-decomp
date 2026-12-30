#include "m2c_prelude.h"
#include "mode_exit.h"
extern s32 g_fade_ready_004281EC;
void finish_mode_0x02_fade(void)
{
    if (leave_mode_if_requested())
        return;
    if (g_fade_ready_004281EC)
        initialize_game_mode_runtime(4);
}
