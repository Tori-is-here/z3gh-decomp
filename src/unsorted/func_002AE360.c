#include "m2c_prelude.h"

M2C_UNK func_00145040();
M2C_UNK func_00145200(s32, s32, f32);
M2C_UNK advance_render_animation_node(s32, f32);
M2C_UNK collect_render_queue_records();
M2C_UNK pop_render_state_record();
M2C_UNK push_render_state_record();
M2C_UNK set_resource_translation_context();
extern s32 D_00427EB8;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern u8 *D_00428480;
extern M2C_UNK D_0058664E[];
extern s8 D_0046A5D6[];
extern f32 D_004960D0[];

void func_002AE360(void)
{
    s32 a0;
    s32 a1;
    s32 v1;
    s32 node;
    u8 *s;
    s = D_00428480;
    if (*((u16 *)(((u8 *)D_0058664E) + *D_0046A5D6 * 0xB8)) & 0x50) {
        func_00145200(0, 0, *D_004960D0);
        if (!(*D_004960D0 <= 0.0f)) {
            func_00145040(0, 0, 2, 0);
        }
        *((s32 *)(s + 0x7C)) = *((s32 *)(s + 0x7C)) + 1;
        *((s32 *)(s + 0x7C)) = *((s32 *)(s + 0x7C)) & 1;
    }
    v1 = *((s32 *)(s + 0x14)) + 0xC0000000;
    if (*((s32 *)(s + 0x7C)) == 0) {
        a0 = *((s32 *)(s + 0x78));
        a1 = (v1 << 9) + 0x890000;
        D_004282F8 = a0;
        D_00428300 = a1;
        D_004282FC = 0;
        set_resource_translation_context(a0, a1);
        D_00427EB8 = 0;
        node = *((s32 *)(s + 0x88));
        push_render_state_record(0);
        push_render_state_record(0);
        advance_render_animation_node(node, 1.0f);
        pop_render_state_record();
        collect_render_queue_records(node);
        pop_render_state_record();
    } else {
        a0 = *((s32 *)(s + 0x78));
        a1 = (v1 << 9) + 0x890000;
        D_004282F8 = a0;
        D_00428300 = a1;
        D_004282FC = 0;
        set_resource_translation_context(a0, a1);
        D_00427EB8 = 0;
        node = *((s32 *)(s + 0x8C));
        push_render_state_record(0);
        push_render_state_record(0);
        advance_render_animation_node(node, 1.0f);
        pop_render_state_record();
        collect_render_queue_records(node);
        pop_render_state_record();
    }
}
