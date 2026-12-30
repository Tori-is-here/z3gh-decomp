#include "m2c_prelude.h"
#include "task_callback.h"

M2C_UNK func_002BF010();
M2C_UNK func_002C84A0();
M2C_UNK flush_render_queue_records();
s32 request_audio_resource_on_route();
void set_audio_route_gain(s32 route, f32 gain);
M2C_UNK set_audio_route_state();
M2C_UNK set_resource_translation_context();
extern s32 D_00427EB8;
extern f32 D_0042803C;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern void *g_mode_reset_word_004284D8;
extern f32 D_004960D4[4];
extern void func_002C09A0();

void func_002C0E50(void *arg0)
{
    f32 temp_f1;
    s8 *new_var;
    s32 temp_a0;
    void *temp_s1;
    temp_s1 = *((void **)(((s8 *)arg0) + 0x30));
    temp_a0 = *((s32 *)(((s8 *)g_mode_reset_word_004284D8) + 0x10));
    D_004282F8 = temp_a0;
    D_00428300 = 0x1000;
    D_004282FC = 0;
    set_resource_translation_context(temp_a0, 0x1000);
    D_00427EB8 = 0;
    func_002BF010(temp_s1);
    flush_render_queue_records();
    temp_f1 = *((f32 *)(((s8 *)temp_s1) + 0x7c)) - D_0042803C;
    *((f32 *)(((s8 *)temp_s1) + 0x7c)) = temp_f1;
    if (temp_f1 <= 0.0f) {
        *(((s8 *)temp_s1) + 0x71) = 2;
        *(((s8 *)temp_s1) + 0x75) = 3;
        func_002C84A0(*((s32 *)(((s8 *)temp_s1) + 0x54)), 0);
        *((s32 *)(((u8 *)temp_s1) + 0x64)) = 0;
        *((f32 *)(((u8 *)temp_s1) + 0x60)) = 0.0f;
        new_var = temp_s1;
        *((s32 *)(new_var + 0x6C)) = request_audio_resource_on_route(1, 0x2111C, 0);
        set_audio_route_gain(*((s32 *)(new_var + 0x6C)), D_004960D4[0]);
        set_audio_route_state(*((s32 *)(new_var + 0x6C)), 1);
        *(((u8 *)temp_s1) + 0x68) = 0;
        *((f32 *)(((u8 *)temp_s1) + 0x5C)) = 5.0f;
        *(((u8 *)temp_s1) + 0x70) = 0;
        set_task_callback(arg0, func_002C09A0);
    }
}
