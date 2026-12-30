#include "m2c_prelude.h"
#include "mode_exit.h"

M2C_UNK func_00268080();
M2C_UNK func_0026D090();
M2C_UNK func_002724F0();
M2C_UNK func_002A3580();
M2C_UNK func_002C1390();
M2C_UNK func_002CC480();
M2C_UNK func_002EAD10();
M2C_UNK begin_scene_effect_resource_sequence();
extern s32 g_fade_ready_004281EC;
extern s32 g_mode_runtime_reset_word_004281F0;
extern s16 D_004281F8;
extern void advance_game_mode_runtime_handoff();

void dispatch_game_mode_5_followup_callback(u8 *arg0)
{
    M2C_UNK *var_v1_2;
    s32 var_v1;
    var_v1 = leave_mode_if_requested();
    if (var_v1 == 0 && g_fade_ready_004281EC != 0) {
        var_v1_2 =
            (&advance_game_mode_runtime_handoff == 0) ? ((void *)0) : (&advance_game_mode_runtime_handoff);
        *((void **)(arg0 + 0x1C)) = var_v1_2;
        switch (var_v1 = g_mode_runtime_reset_word_004281F0) {
        case 6:
            *D_0046A624 = 1;
            func_002A3580(var_v1);
            break;

        case 16:
            *D_0046A624 = 1;
            func_002CC480(var_v1);
            break;

        case 19:
            *D_0046A624 = 1;
            func_002C1390(D_004281F8, 0);
            break;

        case 28:
            *D_0046A624 = 0;
            func_002EAD10(var_v1);
            break;

        case 22:
            *D_0046A624 = 1;
            func_002724F0(var_v1);
            break;

        case 4:
            *D_0046A624 = 0;
            func_00268080(D_004281F8);
            break;

        case 14:
            *D_0046A624 = 1;
            func_0026D090(D_004281F8, 0);
            break;

        case 23:
            *D_0046A624 = 1;
            begin_scene_effect_resource_sequence((s8)D_004281F8);
            break;
        }
    }
}
