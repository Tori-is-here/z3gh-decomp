#include "m2c_prelude.h"
#include "task_callback.h"

u8 *func_002FAAE0(s16 arg0);
M2C_UNK func_00313190();
M2C_UNK func_00313460();
void sample_render_track_c_from_segment_chain(s32, f32 *, s32, f32);
extern f32 D_0042803C;
extern s16 D_00578826[100];
extern void func_00313870();

void func_003139D0(void *arg0)
{
    f32 new_var[8];
    f32 temp_f1;
    void *temp_s1;
    temp_s1 = *((void **)(((s8 *)arg0) + 0x30));
    func_00313190(temp_s1);
    temp_f1 = *((f32 *)(((s8 *)temp_s1) + 0x40)) - D_0042803C;
    *((f32 *)(((s8 *)temp_s1) + 0x40)) = temp_f1;
    if (temp_f1 > 0.0f) {
        return;
    }
    *((u8 **)(((s8 *)temp_s1) + 0x10)) = func_002FAAE0(D_00578826[0]);
    sample_render_track_c_from_segment_chain(
        *((s32 *)(((s8 *)(*((void **)(((s8 *)(*((void **)temp_s1))) + 0x1C)))) + 0x24)), &new_var[0], -1,
        0.0f);
    *((f32 *)(((s8 *)temp_s1) + 0x34)) = new_var[0];
    *((f32 *)(((s8 *)temp_s1) + 0x38)) = new_var[1];
    *((s32 *)(((s8 *)temp_s1) + 0x3C)) = 0x42700000;
    func_00313460(temp_s1);
    *((TaskCallback *)(((s8 *)arg0) + 0x1C)) = checked_callback(func_00313870);
}
