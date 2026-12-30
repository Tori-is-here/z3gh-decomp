#include "m2c_prelude.h"
M2C_UNK func_002716E0();
s32 func_002BC250();
M2C_UNK build_and_dispatch_render_records_from_source_graph(s32, s32, f32);
M2C_UNK load_default_render_state_record();
M2C_UNK pop_render_state_record();
M2C_UNK push_render_state_record();
s32 query_render_animation_mask(s32, f32);
M2C_UNK queue_zbuf_register_update();
M2C_UNK set_resource_translation_context();
extern s32 D_00427EB8;
extern f32 D_0042803C;
extern s32 D_004282F8, D_004282FC, D_00428300;
extern u8 *D_00428394;

void func_00272830(u8 *arg0)
{
    s32 temp_a0;
    s32 mask;
    s8 **temp_s2;
    u8 *temp_s0;
    temp_a0 = M2C_FIELD(D_00428394, s32 *, 0x1C);
    D_004282F8 = temp_a0;
    D_00428300 = 0x11401100;
    D_004282FC = 0;
    set_resource_translation_context(temp_a0, 0x11401100);
    D_00427EB8 = 0;
    queue_zbuf_register_update(0, 1);
    push_render_state_record(0);
    load_default_render_state_record(0);
    temp_s0 = D_00428394 + 0x28;
    build_and_dispatch_render_records_from_source_graph(
        M2C_FIELD(M2C_FIELD(M2C_FIELD(D_00428394, u8 **, 0x18), u8 **, 0x14), s32 *,
                  M2C_FIELD(D_00428394, s32 *, 0x28) * 4),
        1, M2C_FIELD(D_00428394, s32 *, 0x30) * D_0042803C);
    M2C_FIELD(temp_s0, s32 *, 8) = M2C_FIELD(temp_s0, s32 *, 8) + 1;
    pop_render_state_record();
    queue_zbuf_register_update(0, 0);
    temp_s2 = (s8 **)(M2C_FIELD(D_00428394, u8 **, 0x14) + 0x30);
    mask = -1;
    mask &= query_render_animation_mask(
        M2C_FIELD(M2C_FIELD(M2C_FIELD(D_00428394, u8 **, 0x18), u8 **, 0x1C), s32 *, 0xC),
        M2C_FIELD(D_00428394, s32 *, 0x30) * D_0042803C);
    if (mask == 0xFF) {
        if (*(*temp_s2) <= 7 || func_002BC250(0) != 9) {
            return;
        }
        func_002716E0();
        M2C_FIELD(arg0, s32 *, 0x1C) = 0;
    }
}
