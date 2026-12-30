#include "m2c_prelude.h"
#include "mode_exit.h"

M2C_UNK func_002A3580();
extern s32 g_fade_ready_004281EC;
extern void finish_mode_0x06_request();

void dispatch_mode_0x06_from_mode_0x0d_followup(u8 *arg0)
{
    M2C_UNK *var_v0;
    if (!leave_mode_if_requested() && g_fade_ready_004281EC != 0) {
        var_v0 = (&finish_mode_0x06_request == NULL) ? (NULL) : (&finish_mode_0x06_request);
        M2C_FIELD(arg0, M2C_UNK **, 0x1C) = var_v0;
        *D_0046A624 = 1;
        func_002A3580();
    }
}
