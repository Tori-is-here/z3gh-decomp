#include "m2c_prelude.h"
#include "task_callback.h"

void func_002F1360(void *arg0, f32 arg1);
M2C_UNK stop_sofdec_playback_slot();
extern f32 D_0042803C;
extern void func_002F1FE0();

extern void prepare_dual_context_records();
void func_002F2070(void *arg0)
{
    f32 temp_f1;
    f32 var_f12;
    void *temp_s1;
    temp_s1 = ((u8 *)arg0) + 0x30;
    var_f12 = 1.0f;
    if (*((s32 *)(((s8 *)arg0) + 0x38)) == 1) {
        var_f12 = *((f32 *)(((s8 *)temp_s1) + 4)) / 50.0f;
    }
    func_002F1360(temp_s1, var_f12);
    prepare_dual_context_records(2);
    temp_f1 = *((f32 *)(((s8 *)temp_s1) + 4)) - D_0042803C;
    *((f32 *)(((s8 *)temp_s1) + 4)) = temp_f1;
    if (temp_f1 > 0.0f) {
        return;
    }
    stop_sofdec_playback_slot(*((s32 *)(((s8 *)temp_s1) + 0xC)));
    *((TaskCallback *)(((s8 *)arg0) + 0x1C)) = checked_callback(func_002F1FE0);
}
