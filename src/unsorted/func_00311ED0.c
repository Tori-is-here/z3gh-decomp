#include "m2c_prelude.h"
#include "task_callback.h"

void func_001327B0(void *arg0, s32 arg1, float arg2, float arg3);
s32 func_00289170();
M2C_UNK func_002891A0();
M2C_UNK begin_fade_increment();
void configure_view_projection_state(void *arg0, float arg1, float arg2);
M2C_UNK retire_tcb_records_for_callback_slot();
M2C_UNK transform_four_vectors_with_two_global_matrices();
extern void *g_mode_reset_word_0042855C;
extern void func_00311E00();

void func_00311ED0(void *arg0)
{
    s32 sp30[24];
    void *temp_s0;
    temp_s0 = g_mode_reset_word_0042855C;
    func_001327B0(sp30, 0, 0.0f, 0.0f);
    configure_view_projection_state(sp30, 0.0f, 0.0f);
    transform_four_vectors_with_two_global_matrices(0);
    if (func_00289170() < 8) {
        return;
    }
    func_002891A0();
    begin_fade_increment(9, 0);
    retire_tcb_records_for_callback_slot(*((s32 *)(((s8 *)temp_s0) + 4)));
    *((s32 *)(((s8 *)temp_s0) + 8)) = 0;
    *((TaskCallback *)(((s8 *)arg0) + 0x1C)) = checked_callback(func_00311E00);
}
