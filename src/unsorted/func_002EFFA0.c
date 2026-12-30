#include "m2c_prelude.h"

M2C_UNK func_002C84A0();
M2C_UNK func_002EE750();
s32 acquire_render_record_node(s32, float);
s32 build_render_node_from_source(s32, float);
M2C_UNK collect_render_node_graph();
s32 get_audio_route_state();
M2C_UNK set_resource_translation_context();
extern u8 D_00426D60[];
extern s32 D_00427EB8;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern u16 D_0058664E[];
extern u16 D_005866AE[];
extern u16 D_00586706[];
extern u16 D_00586766[];
extern void func_002EF8D0(u8 *);
typedef struct Obj { u8 pad[0x1C]; void (*cb)(u8 *); u8 pad2[0x10]; u8 *s1; } Obj;

void func_002EFFA0(Obj *arg0)
{
    s32 temp_a0_2;
    s8 *new_var;
    s32 temp_a0_3;
    long temp_a0_4;
    s32 temp_a0_5;
    u16 var_s0;
    u8 temp_a0;
    u8 *temp_s1;
    temp_s1 = arg0->s1;
    temp_a0 = *(temp_s1 + 0xE2);
    var_s0 = 0;
    if (temp_a0 & 1) {
        var_s0 |= *D_0058664E | *D_005866AE;
    }
    if (temp_a0 & 2) {
        var_s0 |= *D_00586706 | *D_00586766;
    }
    func_002EE750(temp_s1);
    if (*((s8 *)(temp_s1 + 0xE0)) == 0 && audio_routes_all_report_state_3(*((s32 *)(temp_s1 + 0x124))) != 0) {
        set_audio_route_state(*((s32 *)(temp_s1 + 0x124)), 0);
        *(temp_s1 + 0xE0) = 1;
    }
    if (get_audio_route_state(*((s32 *)(temp_s1 + 0x124))) != 5 &&
        !(var_s0 & 0xFFFF & (0x50A0 & 0xFFFFFFFFu))) {
        return;
    }
    *((s16 *)(*((u8 **)(temp_s1 + 0x128)) + 0x34)) = *((s16 *)(temp_s1 + 0x104));
    *(temp_s1 + 0xE3) = 0;
    temp_a0_2 = *((s32 *)(temp_s1 + 4));
    D_004282F8 = temp_a0_2;
    D_00428300 = 0x7000;
    D_004282FC = 0;
    set_resource_translation_context(temp_a0_2, 0x7000);
    D_00427EB8 = 0;
    new_var = (s8 *)temp_s1;
    temp_a0_3 = *((s32 *)(new_var + 0x14));
    if (temp_a0_3 != 0) {
        collect_render_node_graph(temp_a0_3, 0);
    }
    *((s32 *)(new_var + 0x14)) =
        build_render_node_from_source(*((s32 *)(*((u8 **)(*((u8 **)new_var) + 0x14)) + 0x14)), 0.0f);
    func_002C84A0(*((s32 *)(new_var + 8)), -1);
    *(new_var + 0x108) = 2;
    temp_a0_4 = *((s32 *)(new_var + 4));
    D_004282F8 = temp_a0_4;
    D_00428300 = 0x7000;
    D_004282FC = 0;
    set_resource_translation_context(temp_a0_4, 0x7000);
    D_00427EB8 = 0;
    temp_a0_5 = *((s32 *)(new_var + 0x20));
    if (temp_a0_5 != 0) {
        collect_render_node_graph(temp_a0_5, 0);
    }
    *((s32 *)(temp_s1 + 0x20)) = acquire_render_record_node(
        (*((s32 **)(*((u8 **)new_var) + 0x1C)))[D_00426D60[*((s16 *)(new_var + 0x104))]], 0.0f);
    arg0->cb = (func_002EF8D0 == 0) ? (0) : (func_002EF8D0);
}
