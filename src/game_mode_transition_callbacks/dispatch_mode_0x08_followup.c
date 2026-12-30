#include "m2c_prelude.h"
#include "mode_exit.h"

M2C_UNK func_002A3580();
M2C_UNK func_002B03A0();
M2C_UNK func_00312AC0();
M2C_UNK func_0031B190();
extern s32 g_fade_ready_004281EC;
extern s32 D_004281F0;
extern void advance_mode_0x0c_group_handoff();

void dispatch_mode_0x08_followup(u8 *arg0)
{
    M2C_UNK *var_v1_2;
    if (!leave_mode_if_requested() && g_fade_ready_004281EC != 0) {
        if (advance_mode_0x0c_group_handoff == 0) {
            var_v1_2 = 0;
        } else {
            var_v1_2 = &advance_mode_0x0c_group_handoff;
        }
        *((M2C_UNK **)(arg0 + 0x1C)) = var_v1_2;
        switch (D_004281F0) {
        case 6:
            *D_0046A624 = 1;
            func_002A3580(D_004281F0);
            break;

        case 9:
            *D_0046A624 = 1;
            func_002B03A0(D_004281F0);
            break;

        case 11:
            *D_0046A624 = 1;
            func_00312AC0(D_004281F0);
            break;

        case 12:
            *D_0046A624 = 1;
            func_0031B190(D_004281F0);
            break;
        }
    }
}
