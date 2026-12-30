#include "m2c_prelude.h"

M2C_UNK collect_render_node_graph();
M2C_UNK collect_render_queue_records();
M2C_UNK set_resource_translation_context();
s32 build_render_node_from_source(s32 a, f32 b);
void advance_render_animation_node(s32 a, f32 b);
extern s32 D_00427EB8;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;

void func_00268C60(void *arg0)
{
    s8 *new_var2;
    s32 temp_a0;
    s32 var_s1;
    var_s1 = *((s32 *)(((s8 *)arg0) + 0xC));
    temp_a0 = *((s32 *)(((s8 *)arg0) + 4));
    D_004282F8 = temp_a0;
    D_00428300 = 0x1000;
    D_004282FC = 0;
    set_resource_translation_context(temp_a0, 0x1000);
    D_00427EB8 = 0;
    new_var2 = arg0;
    if (!(*((u16 *)(new_var2 + 0x48)) & 1)) {
        if (var_s1 == 0) {
            *((s32 *)(new_var2 + 0xC)) = build_render_node_from_source(
                *((s32 *)(*((s32 *)(((s8 *)(*((void **)new_var2))) + 0x14)) + 0x10)), 0.0f);
            var_s1 = *((s32 *)(new_var2 + 0xC));
        } else {
            if (*((f32 *)(new_var2 + 0x50)) < 0.0f) {
                collect_render_node_graph(var_s1, 1);
                *((s32 *)(new_var2 + 0xC)) = build_render_node_from_source(
                    *((s32 *)(*((s32 *)(((s8 *)(*((void **)new_var2))) + 0x14)) + 0x14)), 0.0f);
                *((u16 *)(new_var2 + 0x48)) = *((u16 *)(new_var2 + 0x48)) | 1;
                var_s1 = *((s32 *)(new_var2 + 0xC));
            } else {
                *((f32 *)(new_var2 + 0x50)) = *((f32 *)(((s8 *)arg0) + 0x50)) - 1.0f;
            }
        }
    }
    advance_render_animation_node(var_s1, 1.0f);
    collect_render_queue_records(var_s1);
}
