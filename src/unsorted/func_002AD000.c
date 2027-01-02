#include "m2c_prelude.h"
#include "task_callback.h"

extern s32 **D_00428480;
extern void begin_fade_decrement_with_callbacks(s32, s32, s32);
extern void func_0012E450(f32);
extern void launch_script_thread_from_callback_slot(s32, u32);
extern void func_002ACFF0();

/* Called every frame: on the second call it ends the fade and starts the next step of the task. */
void func_002AD000(void *task)
{
    static s32 calls;

    if (++calls <= 1)
        return;
    calls = 0;
    begin_fade_decrement_with_callbacks(-1, 0, 0);
    func_0012E450(1.0f);
    launch_script_thread_from_callback_slot((s32)D_00428480[0], 0);
    set_task_callback(task, func_002ACFF0);
}
