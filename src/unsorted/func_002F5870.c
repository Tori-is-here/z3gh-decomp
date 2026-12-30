#include "m2c_prelude.h"

void func_002F3EC0(s32);
void func_002F3ED0(s32);
void func_002F4FE0(void);
s32 acquire_render_record_node(s32, float);
void advance_render_animation_node(s32, float);
M2C_UNK dispatch_character_state_action();
void set_resource_translation_context(s32, s32);
extern u8 *D_004110A0[];
extern s32 D_00427EB8;
extern u8 *D_00428160;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern u8 *D_00428538;

void func_002F5870(s32 arg0, u32 arg1)
{
    s32 temp_a0;
    u32 temp_v1;
    u8 *new_var4[2];
    u8 *temp_s1;
    new_var4[1] = D_00428538;
    if (new_var4[1] == 0) {
        return;
    }
    *((s32 *)new_var4[1]) = arg0;
    *((u8 **)(new_var4[1] + 0x14)) = D_004110A0[arg0] + arg1 * 12;
    *((s32 *)(new_var4[1] + 0x18)) = 0;
    *((s32 *)(new_var4[1] + 0x1C)) = 0;
    *((s32 *)(new_var4[1] + 0x20)) = 0;
    *((s32 *)(new_var4[1] + 0xC)) = -1;
    *((s32 *)(new_var4[1] + 0x48)) = *(*((s32 **)(new_var4[1] + 0x14)));
    *((s32 *)(new_var4[1] + 0x24)) = 0;
    temp_v1 = *((s16 *)(*((u8 **)(new_var4[1] + 0x14)) + 8));
    temp_s1 = D_00428160 + 0x830;
    temp_v1 += 0x2D8;
    if (*((s32 *)(temp_s1 + 0xB70)) != temp_v1) {
        *((s16 *)(temp_s1 + 0xCB4)) = 1;
        *((s32 *)(temp_s1 + 0xB70)) = temp_v1;
        *((s16 *)(temp_s1 + 0xCB6)) = 1;
        dispatch_character_state_action(temp_s1, 0xF);
        *((float *)(temp_s1 + 0xCA4)) = 1.0f;
        *((s32 *)(temp_s1 + 0xCA8)) = 0;
    }
    temp_a0 = *((s16 *)(*((u8 **)(new_var4[1] + 0x14)) + 0xA));
    new_var4[0] = D_00428160 + 0x2860;
    temp_a0 += 0x2D8;
    if (*((s32 *)(new_var4[0] + 0xB70)) != temp_a0) {
        *((s16 *)(new_var4[0] + 0xCB4)) = 1;
        *((s32 *)(new_var4[0] + 0xB70)) = temp_a0;
        *((s16 *)(new_var4[0] + 0xCB6)) = 1;
        dispatch_character_state_action(new_var4[0], 0xF);
        *((float *)(new_var4[0] + 0xCA4)) = 1.0f;
        *((s32 *)(new_var4[0] + 0xCA8)) = 0;
    }
    func_002F3ED0(0);
    func_002F3EC0(0);
    func_002F4FE0();
    if (*((s32 *)(new_var4[1] + 8)) == 0) {
        *((s32 *)(new_var4[1] + 8)) = acquire_render_record_node(
            *((s32 *)(*((u8 **)(*((u8 **)(new_var4[1] + 0x50)) + 0x1C)) + 0xC0)), 0.0f);
        arg0 = *((s32 *)(new_var4[1] + 0x54));
        D_004282F8 = arg0;
        D_00428300 = 0x05000000;
        D_004282FC = 0;
        set_resource_translation_context(arg0, 0x05000000);
        D_00427EB8 = 0;
        advance_render_animation_node(*((s32 *)(new_var4[1] + 8)), 0.0f);
    }
}
