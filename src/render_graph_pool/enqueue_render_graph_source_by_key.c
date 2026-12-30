#include "m2c_prelude.h"

s32 build_render_node_from_source(s32 arg0, f32 arg1);
M2C_UNK memset_00125858();
extern s32 D_004282E8;
extern s32 D_004282EC;
extern s32 D_004282F4;
extern u32 *D_005418D4[4];

u8 *enqueue_render_graph_source_by_key(s32 arg0, s32 arg1, s32 arg2, u32 arg3)
{
    s32 temp_v1;
    u32 *var_a0;
    u8 *temp_s0;
    temp_v1 = D_004282EC;
    temp_v1 = temp_v1 + 1;
    temp_s0 = (unsigned char *)(*((s32 *)(D_004282E8 + D_004282EC * 4)));
    D_004282EC = temp_v1;
    if (temp_v1 == D_004282F4) {
        D_004282EC = 0;
    }
    memset_00125858(temp_s0, 0, 0x20);
    *((s32 *)(temp_s0 + 0x18)) = build_render_node_from_source(arg0, 0.0f);
    *((u32 *)temp_s0) = arg3;
    *((s32 *)(temp_s0 + 4)) = arg1;
    *((s32 *)(temp_s0 + 8)) = arg2;
    for (var_a0 = D_005418D4[0]; *var_a0 <= arg3; var_a0 = *((u32 **)(((s8 *)var_a0) + 0x14))) {
    }

    *((u8 **)(temp_s0 + 0x10)) = *((u8 **)(((s8 *)var_a0) + 0x10));
    *((u8 **)(*((u8 **)(((s8 *)var_a0) + 0x10)) + 0x14)) = temp_s0;
    *((u8 **)(((s8 *)var_a0) + 0x10)) = temp_s0;
    *((u32 **)(temp_s0 + 0x14)) = var_a0;
    return temp_s0;
}
