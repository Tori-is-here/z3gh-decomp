#include "m2c_prelude.h"
#include "task_callback.h"

extern s32 g_mode_reset_word_004284C8;
extern void func_002BB340();

void func_002BB300(void *arg0)
{
    if (M2C_FIELD(g_mode_reset_word_004284C8 + M2C_FIELD(arg0, s32 *, 0x30) * 0x1CC, s32 *, 0x50) == 5) {
        set_task_callback(arg0, func_002BB340);
    }
}
