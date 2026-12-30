#include "m2c_prelude.h"
void func_00269D00(void *);
s32 acquire_render_record_node(s32, float);
s32 build_render_node_from_source(s32, float);
void collect_render_node_graph(s32, s32);
void set_resource_translation_context(s32, s32);
extern s32 D_00427EB8, D_004282F8, D_004282FC, D_00428300;

void func_0026A1B0(u8 *arg0)
{
    s32 i;
    s32 a;
    a = *((s32 *)(arg0 + 4));
    D_004282F8 = a;
    D_00428300 = 0x1000;
    D_004282FC = 0;
    set_resource_translation_context(a, 0x1000);
    D_00427EB8 = 0;
    *((s32 *)(arg0 + 0x10)) = build_render_node_from_source((*((s32 **)(*((u8 **)arg0) + 0x14)))[0], 0.0f);
    for (i = 0; i < 12; i++) {
        *((s32 *)(arg0 + i * 4 + 0x14)) =
            acquire_render_record_node((*((s32 **)(*((u8 **)arg0) + 0x1C)))[i + 0x1D], 0.0f);
    }

    a = *((s32 *)(arg0 + 4));
    D_004282F8 = a;
    D_00428300 = 0x1000;
    D_004282FC = 0;
    set_resource_translation_context(a, 0x1000);
    D_00427EB8 = 0;
    *((s32 *)(arg0 + 0x44)) = build_render_node_from_source((*((s32 **)(*((u8 **)arg0) + 0x14)))[1], 0.0f);
    *((s32 *)(arg0 + 0x48)) = build_render_node_from_source((*((s32 **)(*((u8 **)arg0) + 0x14)))[2], 0.0f);
    a = *((s32 *)(arg0 + 4));
    D_004282F8 = a;
    D_00428300 = 0x1000;
    D_004282FC = 0;
    set_resource_translation_context(a, 0x1000);
    D_00427EB8 = 0;
    a = *((s32 *)(arg0 + 0x4C));
    if (a)
        collect_render_node_graph(a, 1);
    *((s32 *)(arg0 + 0x4C)) =
        acquire_render_record_node((*((s32 **)(*((u8 **)arg0) + 0x1C)))[0xA4 / 4], 0.0f);
    a = *((s32 *)(arg0 + 0x50));
    if (a)
        collect_render_node_graph(a, 1);
    *((s32 *)(arg0 + 0x50)) =
        acquire_render_record_node((*((s32 **)(*((u8 **)arg0) + 0x1C)))[0xB0 / 4], 0.0f);
    a = *((s32 *)(arg0 + 4));
    D_004282F8 = a;
    D_00428300 = 0x1000;
    D_004282FC = 0;
    set_resource_translation_context(a, 0x1000);
    D_00427EB8 = 0;
    a = *((s32 *)(arg0 + 0x80));
    if (a)
        collect_render_node_graph(a, 1);
    *((s32 *)(arg0 + 0x80)) =
        acquire_render_record_node((*((s32 **)(*((u8 **)arg0) + 0x1C)))[0xFC / 4], 0.0f);
    a = *((s32 *)(arg0 + 0x84));
    if (a)
        collect_render_node_graph(a, 1);
    *((s32 *)(arg0 + 0x84)) =
        acquire_render_record_node((*((s32 **)(*((u8 **)arg0) + 0x1C)))[0x108 / 4], 0.0f);
    func_00269D00(arg0);
}
