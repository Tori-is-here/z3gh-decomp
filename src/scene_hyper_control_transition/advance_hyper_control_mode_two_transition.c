#include "m2c_prelude.h"
#include "task_callback.h"

M2C_UNK func_001F3600();
M2C_UNK func_00298030();
M2C_UNK begin_fade_decrement();
s32 is_hyper_control_transition_pending();
extern M2C_UNK func_00299A10[];
extern s32 D_0055ED00[];
extern void func_0029B730();

extern void func_002A0DE0(s32);
void advance_hyper_control_mode_two_transition(u8 *arg0)
{
    func_00298030();
    if (is_hyper_control_transition_pending() == 0) {
        switch (*D_0055ED00) {
        case 6:
            func_001F3600(0xA, 0);
            set_task_callback(arg0, func_00299A10);
            break;

        default:
            begin_fade_decrement(-1, 0);
            func_002A0DE0(1);
            set_task_callback(arg0, func_0029B730);
        }
    }
}
