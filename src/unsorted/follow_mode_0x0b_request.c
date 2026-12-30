#include "m2c_prelude.h"
#include "mode_exit.h"

M2C_UNK func_0031B1D0();
extern s32 g_mode_runtime_reset_word_004281F0;
extern void dispatch_mode_0x0b_followup();

void follow_mode_0x0b_request(u8 *arg0)
{
    s32 new_var;
    M2C_UNK *var_v0;
    if (!leave_mode_if_requested() && (new_var = g_mode_runtime_reset_word_004281F0) != -1) {
        var_v0 = (&dispatch_mode_0x0b_followup == 0) ? ((void *)0) : (&dispatch_mode_0x0b_followup);
        *((M2C_UNK **)(arg0 + 0x1C)) = var_v0;
        func_0031B1D0(new_var);
    }
}
