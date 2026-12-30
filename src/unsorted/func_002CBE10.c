#include "m2c_prelude.h"
#include "task_callback.h"

M2C_UNK func_00134600();
M2C_UNK func_002C84A0();
M2C_UNK func_002C89D0();
void advance_render_animation_node(s32 a, f32 b);
M2C_UNK collect_render_queue_records();
M2C_UNK flush_render_queue_records();
s32 request_audio_resource_on_route();
void set_audio_route_gain(s32 a, f32 b);
M2C_UNK set_audio_route_state();
M2C_UNK set_resource_translation_context();
extern s32 D_00427EB8;
extern f32 D_0042803C;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern f32 D_004960D4[];
extern void func_002CB740();

void func_002CBE10(u8 *arg0)
{
    u8 *temp_s2;
    s32 temp_a0;
    s32 temp_s1;
    f32 temp_f1;
    temp_s2 = *((u8 **)(arg0 + 0x30));
    temp_a0 = *((s32 *)(temp_s2 + 4));
    D_004282F8 = temp_a0;
    D_00428300 = 0x2000;
    D_004282FC = 0;
    set_resource_translation_context(temp_a0, 0x2000);
    D_00427EB8 = 0;
    temp_a0 = *((s32 *)(temp_s2 + 4));
    D_004282F8 = temp_a0;
    D_00428300 = 0x2000;
    D_004282FC = 0;
    set_resource_translation_context(temp_a0, 0x2000);
    D_00427EB8 = 0;
    temp_s1 = *((s32 *)(temp_s2 + 8));
    if (temp_s1 != 0) {
        advance_render_animation_node(temp_s1, 1.0f);
        collect_render_queue_records(temp_s1);
    }
    func_002C89D0(temp_s2);
    flush_render_queue_records();
    func_00134600(0, 0);
    temp_f1 = *((f32 *)(temp_s2 + 0xD8)) - D_0042803C;
    *((f32 *)(temp_s2 + 0xD8)) = temp_f1;
    if (temp_f1 <= 0.0f) {
        *((s32 *)(temp_s2 + 0xb8)) = 3;
        *((f32 *)(temp_s2 + 0xB4)) = 0.0f;
        *((s32 *)(temp_s2 + 0xDC)) = request_audio_resource_on_route(1, 0x2112B, 0);
        set_audio_route_gain(*((s32 *)(temp_s2 + 0xDC)), D_004960D4[0]);
        set_audio_route_state(*((s32 *)(temp_s2 + 0xDC)), 1);
        *(temp_s2 + 0xbc) = 0;
        *((f32 *)(temp_s2 + 0xB0)) = 5.0f;
        *(temp_s2 + 0xC4) = 1;
        func_002C84A0(*((s32 *)(temp_s2 + 0x9C)), *(temp_s2 + 0xC3));
        set_task_callback(arg0, func_002CB740);
    }
}
