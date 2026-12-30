#include "m2c_prelude.h"
#include "task_callback.h"

M2C_UNK func_00134600();
M2C_UNK func_002C89D0();
M2C_UNK func_002C9950();
void advance_render_animation_node(void *a, f32 f);
void collect_render_queue_records(void *a);
void flush_render_queue_records();
void set_resource_translation_context(s32 a, s32 b);
extern s32 D_00427EB8;
extern f32 D_0042803C;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern void func_002CB430();

extern void func_002C87D0();
void func_002CB580(u8 *arg0)
{
    f32 temp_f1;
    s32 temp_a0;
    u8 *temp_s2;
    s32 temp_s1;
    temp_s2 = *((u8 **)(arg0 + 0x30));
    func_002C87D0(temp_s2, 0);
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
        advance_render_animation_node((void *)temp_s1, 1.0f);
        collect_render_queue_records((void *)temp_s1);
    }
    func_002C89D0(temp_s2);
    flush_render_queue_records();
    func_00134600(0, 0);
    temp_f1 = *((f32 *)(temp_s2 + 0xD8)) - D_0042803C;
    *((f32 *)(temp_s2 + 0xD8)) = temp_f1;
    if (temp_f1 <= 0.0f) {
        *((f32 *)(temp_s2 + 0xD8)) = 30.0f;
        *(temp_s2 + 0xC4) = 5;
        func_002C9950(temp_s2);
        set_task_callback(arg0, func_002CB430);
    }
}
