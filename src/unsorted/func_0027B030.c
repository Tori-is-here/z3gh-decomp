#include "m2c_prelude.h"

#include "progress_menu_task.h"
#include "task_callback.h"
typedef struct {
    MenuTask task;
    u8 scheduler_tail[0x10];
    s32 timer;
} MenuTaskStorage;

extern void func_00271570(s32);
extern void func_00289640(s32);
extern s32 audio_routes_all_report_state_0_or_5(s32);
extern void func_0027B240(MenuTask *);

void func_0027B030(MenuTask *task)
{
    MenuTaskStorage *storage = (MenuTaskStorage *)task;
    MenuStep step;
    storage->timer = (s32)(((u32)storage->timer) + 1u);
    if (!(audio_routes_all_report_state_0_or_5(1) & 5)) {
        return;
    }
    func_00271570(1);
    func_00289640(0);
    task->step.menu = checked_callback(func_0027B240);
}
