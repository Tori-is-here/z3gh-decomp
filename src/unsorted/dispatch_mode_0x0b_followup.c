#include "m2c_prelude.h"
#include "mode_exit.h"

M2C_UNK func_0031B190();
extern s32 g_fade_ready_004281EC;
extern void advance_mode_0x0b_handoff();

void dispatch_mode_0x0b_followup(u8 *arg0)
{
    M2C_UNK *var_v0;
    if (!leave_mode_if_requested() && g_fade_ready_004281EC != 0) {
        var_v0 = (&advance_mode_0x0b_handoff == NULL) ? (NULL) : (&advance_mode_0x0b_handoff);
        M2C_FIELD(arg0, M2C_UNK **, 0x1C) = var_v0;
        *D_0046A624 = 1;
        func_0031B190();
    }
}
