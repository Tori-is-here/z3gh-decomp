#include "m2c_prelude.h"

M2C_UNK func_001F6CA0();
M2C_UNK func_0020B990();
M2C_UNK func_0020BB50();
M2C_UNK func_002D7B40();
extern M2C_UNK g_scene_resource_context_clear_target[];
extern M2C_UNK D_004D2806[];

void apply_collision_scene_action(s32 arg0, s32 arg1)
{
    s32 var_s1;
    switch (arg1) {
    case 9:
        if (arg0 < 0) {
            s8 *var_s0;
            func_0020B990(0x02000008, 0);
            var_s1 = 0;
            var_s0 = g_scene_resource_context_clear_target;
            do {
                *((s16 *)(var_s0 + 0x66)) = 0;
                func_002D7B40(var_s1, 9);
                var_s1 += 1;
                var_s0 += 0x10;
            } while (var_s1 < 4);
            break;
        }
        func_0020B990(1 << arg0 | 0x02000008, 1);
        *((s16 *)(((s8 *)D_004D2806) + arg0 * 0x10)) = 0;
        func_002D7B40(arg0, 9);
        break;

    case 13:
        func_001F6CA0();
        break;

    default:
        func_0020BB50(0x02000001, 1);
        func_0020BB50(0x02000002, 1);
        func_0020BB50(0x02000008, 1);
        func_001F6CA0();
        break;
    }
}
