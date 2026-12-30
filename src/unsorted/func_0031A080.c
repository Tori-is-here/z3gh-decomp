#include "m2c_prelude.h"
#include "task_callback.h"

M2C_UNK set_sofdec_playback_path();
extern M2C_UNK D_004276B0[];
extern f32 D_0042803C;
extern void func_00319FD0();

extern s32 D_00428580;
extern s32 D_0042857C;
void func_0031A080(void *arg0)
{
    f32 temp_f1;
    temp_f1 = *((f32 *)(((s8 *)arg0) + 0x34)) + D_0042803C;
    *((f32 *)(((s8 *)arg0) + 0x34)) = temp_f1;
    if (!(temp_f1 < 77.0f)) {
        set_sofdec_playback_path(D_0042857C, &D_004276B0, 1, -1);
        D_00428580 = 1;
        set_task_callback(arg0, func_00319FD0);
    }
}
