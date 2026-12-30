#include "m2c_prelude.h"

s32 build_render_node_from_source(s32, float);
s32 acquire_render_record_node(s32, float);
void func_002EEE80(void *);
M2C_UNK set_resource_translation_context(s32, s32);
extern u8 D_00426D60[];
extern s32 D_00427EB8;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;

void func_002EED70(void *arg0)
{
    s8 *p = arg0;
    s32 temp_a0;
    temp_a0 = *((s32 *)(p + 0x4));
    D_004282F8 = temp_a0;
    D_00428300 = 0x7000;
    D_004282FC = 0;
    set_resource_translation_context(temp_a0, 0x7000);
    D_00427EB8 = 0;
    *((s32 *)(p + 0x10)) =
        build_render_node_from_source(*((s32 *)(*((s8 **)(*((s8 **)(p + 0x0)) + 0x14)) + 12)), 0.0f);
    *((s32 *)(p + 0x14)) =
        build_render_node_from_source(*((s32 *)(*((s8 **)(*((s8 **)(p + 0x0)) + 0x14)) + 0x10)), 0.0f);
    *((s32 *)(p + 0x18)) =
        build_render_node_from_source(*((s32 *)(*((s8 **)(*((s8 **)(p + 0x0)) + 0x14)) + 0x8)), 0.0f);
    *((s32 *)(p + 0x1c)) =
        build_render_node_from_source(*((s32 *)(*((s8 **)(*((s8 **)(p + 0x0)) + 0x14)) + 0x18)), 0.0f);
    *((s32 *)(p + 0x20)) = acquire_render_record_node(
        *((s32 *)(*((s8 **)(*((s8 **)(p + 0x0)) + 0x1C)) + D_00426D60[*((s16 *)(p + 0x104))] * 4)), 0.0f);
    *((s32 *)(p + 0x24)) =
        build_render_node_from_source(*((s32 *)(*((s8 **)(*((s8 **)(p + 0x0)) + 0x14)) + 0x24)), 0.0f);
    *((s32 *)(p + 0xD0)) =
        acquire_render_record_node(*((s32 *)(*((s8 **)(*((s8 **)(p + 0x0)) + 0x1C)) + 0x138)), 0.0f);
    *((f32 *)(p + 0xD4)) = 5.0f;
    func_002EEE80(arg0);
}
