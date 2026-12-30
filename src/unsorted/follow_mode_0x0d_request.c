#include "m2c_prelude.h"
#include "mode_exit.h"

M2C_UNK func_002A35C0();
extern s32 g_mode_runtime_reset_word_004281F0;
extern void dispatch_mode_0x06_from_mode_0x0d_followup();

void follow_mode_0x0d_request(u8 *arg0)
{
    M2C_UNK *var_v0;
    s32 pending;
    if (!leave_mode_if_requested() && (pending = g_mode_runtime_reset_word_004281F0) != -1) {
        var_v0 = (&dispatch_mode_0x06_from_mode_0x0d_followup == 0)
                     ? ((void *)0)
                     : (&dispatch_mode_0x06_from_mode_0x0d_followup);
        *((M2C_UNK **)(arg0 + 0x1C)) = var_v0;
        func_002A35C0(pending);
    }
}
