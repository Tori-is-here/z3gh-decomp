#include "m2c_prelude.h"

M2C_UNK func_00145710();
M2C_UNK func_0022AA80();
M2C_UNK func_0024B710();

void set_character_animation_state_mode(u8 *arg0, s32 arg1)
{
    s32 var_s0;
    s32 sp40[4];
    s32 pair2[2];
    s32 pair3[2];
    u8 *temp_s2;
    var_s0 = -1;
    if (*((s8 *)(arg0 + 0x2013)) == arg1) {
        return;
    }
    *((s8 *)(arg0 + 0x2013)) = arg1;
    switch (*((s8 *)(arg0 + 0x2013))) {
    case 0:
        var_s0 = 0xB;
        break;

    case 2:
        pair2[0] = (s32)arg0;
        pair2[1] = 7;
        var_s0 = 0xA;
        func_0024B710(-1, *((s64 *)pair2));
        *((s32 *)(arg0 + 0x1864)) = 0xBF800000;
        temp_s2 = arg0 + 0x1AA0;
        if (*((s32 *)(arg0 + 0x1AA4)) > 0) {
            func_00145710(temp_s2);
            *((s32 *)(temp_s2 + 4)) = 0;
        }
        *((s32 *)(arg0 + 0x1CF0)) = -1;
        break;

    case 3:
        pair3[0] = (s32)arg0;
        pair3[1] = 7;
        var_s0 = 0x2F;
        func_0024B710(-1, *((s64 *)pair3));
        *((s32 *)(arg0 + 0x1864)) = 0xBF800000;
        temp_s2 = arg0 + 0x1AA0;
        if (*((s32 *)(arg0 + 0x1AA4)) > 0) {
            func_00145710(temp_s2);
            *((s32 *)(temp_s2 + 4)) = 0;
        }
        *((s32 *)(arg0 + 0x1CF0)) = -1;
        break;
    }

    if (var_s0 != -1) {
        sp40[0] = *((s32 *)(arg0 + 0x1350));
        func_0022AA80(var_s0, sp40);
    }
}
