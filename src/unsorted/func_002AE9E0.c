#include "m2c_prelude.h"

M2C_UNK func_00134600();
M2C_UNK func_002A0DF0();
M2C_UNK func_002ACD90();
f32 func_002B7BA0();
M2C_UNK func_002ED7D0();
void advance_render_animation_node(s32 a, f32 b);
M2C_UNK collect_render_queue_records();
M2C_UNK flush_render_queue_records();
M2C_UNK pop_render_state_record();
M2C_UNK push_render_state_record();
void query_render_animation_mask(s32 a, f32 b);
M2C_UNK set_render_runtime_word_00231E00();
M2C_UNK set_resource_translation_context();
extern s32 D_00427EB8;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern u8 *D_00428480;
extern s16 D_004960B4[];

void func_002AE9E0(void)
{
    s32 temp_a0;
    s8 *new_var2;
    s32 temp_s1;
    u8 *temp_s0;
    s8 *new_var;
    u8 *temp_s0_2;
    temp_s0 = D_00428480;
    func_00134600(0, 0);
    set_render_runtime_word_00231E00(*D_004960B4);
    temp_a0 = *((s32 *)(temp_s0 + 0x78));
    D_004282F8 = temp_a0;
    D_00428300 = 0x890000;
    D_004282FC = 0;
    D_004282FC = 0;
    set_resource_translation_context(temp_a0, 0x890000);
    D_00427EB8 = 0;
    temp_s1 = *((s32 *)(temp_s0 + 0x84));
    push_render_state_record(0);
    push_render_state_record(0);
    advance_render_animation_node(temp_s1, 1.0f);
    pop_render_state_record();
    new_var2 = (s8 *)temp_s0;
    collect_render_queue_records(temp_s1);
    pop_render_state_record();
    flush_render_queue_records();
    new_var = new_var2;
    *((f32 *)(new_var2 + 0x98)) = *((f32 *)(new_var2 + 0x98)) + func_002B7BA0();
    query_render_animation_mask(
        *((s32 *)(*((s32 *)(*((u8 **)(new_var2 + 0x74)) + 0x1C)) + *((s32 *)(new_var + 0x94)) * 4)),
        *((f32 *)(new_var + 0x98)));
    if (!(*((f32 *)(new_var + 0x98)) < 30.0f)) {
        func_002ED7D0();
        *((s32 *)(new_var + 0x7C)) = 0;
        *((f32 *)(new_var + 0x98)) = 0.0f;
        temp_s0_2 = D_00428480;
        if (((void *)(*((s32 *)(temp_s0_2 + 8)))) != 0) {
            func_002ACD90();
        }
        if (*((s32 *)(temp_s0_2 + 0x124)) >= 0) {
            func_002A0DF0();
        }
    }
}
