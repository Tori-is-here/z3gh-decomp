#include <stdint.h>

#include "game_mode_runtime_init.h"
#include "scene_effect_context_update.h"
#include "tcb_scheduler.h"

extern int32_t D_004281F0;
extern void func_00312E00(void);

/* 0x001EBFC0: process the next mode after entering mode 0x19. */
#include "task_callback.h"
#include "mode_exit.h"
void handle_mode_0x19_transition(void *task_context)
{
    if (!leave_mode_if_requested() && D_004281F0 != -1) {
        set_task_callback(task_context, dispatch_mode_0x19_followup);
        switch (D_004281F0) {
        case 0x18:
            dispatch_secondary_scene_runtime_mode();
            break;

        case 0x1A:
            func_00312E00();
            break;

        case 5:
            break;
        }
    }
}
