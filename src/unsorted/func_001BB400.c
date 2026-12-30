#include "m2c_prelude.h"
#include "character_animation_action_abi.h"

M2C_UNK func_001AD910();
M2C_UNK reset_character_animation_action_state();
extern u8 *D_00428160;

void func_001BB400(u8 *arg0)
{
    s16 temp_v0;
    s8 *new_var2;
    s8 *new_var;
    *((s16 *)(arg0 + 0xCAE)) = *((s16 *)((new_var2 = (s8 *)arg0) + 0xCAC));
    *((s16 *)(new_var2 + 0xCAC)) = 0x13;
    if (*((s16 *)(new_var2 + 0xCAE)) == *((s16 *)(new_var2 + 0xCAC))) {
        *((s16 *)(arg0 + 0xCB0)) = *((s16 *)(arg0 + 0xCB0)) + 1;
    } else {
        *((s16 *)(arg0 + 0xCB0)) = 0;
    }
    temp_v0 = *((s16 *)(new_var2 + 0xCAC));
    switch (temp_v0) {
    case 0:
        *((u16 *)(new_var2 + 0xCB2)) = 1U;
        break;

    case 1:
        *((u16 *)(arg0 + 0xCB2)) = 2U;
        break;

    case 4:
        *((u16 *)(arg0 + 0xCB2)) = 4U;
        break;

    case 5:
        *((u16 *)(new_var2 + 0xCB2)) = 8U;
        break;

    case 6:
        *((u16 *)(arg0 + 0xCB2)) = 0x10U;
        break;

    case 7:

    case 8:
        *((u16 *)(arg0 + 0xCB2)) = 0x20U;
        break;

    case 9:
        *((u16 *)(arg0 + 0xCB2)) = 0x40U;
        break;

    case 11:
        *((u16 *)(new_var2 + 0xCB2)) = 0x80U;
        break;

    default:
        *((u16 *)(new_var2 + 0xCB2)) = 0U;
        break;
    }

    new_var = (s8 *)arg0;
    if (*(((s8 *)arg0) + 0x2010) != 0) {
        *((u16 *)(new_var + 0xCB2)) = *((u16 *)(new_var + 0xCB2)) | 0x8000;
    }
    if (*(new_var2 + 0x2011) != 0) {
        *((u16 *)(new_var + 0xCB2)) = *((u16 *)(new_var + 0xCB2)) | 0x4000;
    }
    *((s32 *)(arg0 + 0xB70)) = (*((s16 *)(new_var + 0xCB4)) != 0) ? (0x25) : (0x2B);
    if (*(new_var + 0x1FF9) != 0) {
        *((s32 *)(new_var + 0xB70)) = *((s32 *)(new_var + 0xB70)) + 0x100;
    }
    reset_character_animation_action_state(arg0);
    *((s32 *)(new_var2 + 0xCA4)) = 0x3F800000;
    *((s32 *)(new_var + 0xCA8)) = 0;
    *((s32 *)(new_var2 + 0xCB8)) = 0;
    *(new_var + 0x2003) = 0;
    *(new_var + 0x1FFD) = 1;
    *((s16 *)(new_var + 0x1820)) = 0;
    *(new_var + 0x2004) = 0;
    func_001AD910(arg0 + 0x1360);
    if (*((s16 *)(D_00428160 + 0x8984)) == 0) {
        func_001DE180(arg0, 0);
    }
    *((s32 *)(new_var + 0x180c)) = 0;
}
