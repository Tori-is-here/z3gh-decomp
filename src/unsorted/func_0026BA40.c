#include "m2c_prelude.h"
typedef s32 RenderNode;
typedef struct Obj { s32 n0,n4,n8,n0xC,n0x10,n0x14,n0x18; u8 pad[0x18]; s32 n0x34,n0x38,n0x3C,n0x40; } Obj;
void func_002C84A0(void *, s32);
M2C_UNK collect_render_node_graph();
s32 acquire_render_record_node(void *, float);
s32 build_render_node_from_source(void *, float);
void set_resource_translation_context(s32, s32);
void func_001F3620(s32,s32);
void func_001F3600(s32,s32);
extern s32 D_00427EB8, D_004282F8, D_004282FC, D_00428300;
extern u8 *g_mode_reset_word_00428388;
void func_0026BA40(Obj *arg0)
{
    u8 *s0;
    s32 i;
    s32 *p;
    s32 a;
    func_002C84A0(*((void **)(((u8 *)arg0) + 0x58)), -1);
    *(((u8 *)arg0) + 0x65) = 4;
    s0 = g_mode_reset_word_00428388;
    a = *((s32 *)(s0 + 0x10));
    D_004282F8 = a;
    D_00428300 = 0x1000;
    D_004282FC = 0;
    set_resource_translation_context(a, 0x1000);
    D_00427EB8 = 0;
    if (arg0->n4)
        collect_render_node_graph(arg0->n4, 1);
    arg0->n4 = acquire_render_record_node(
        *((void **)(((u8 *)(*((void **)(((u8 *)(*((void **)(s0 + 12)))) + 0x1C)))) + 0x20)), 0.0f);
    if (arg0->n8)
        collect_render_node_graph(arg0->n8, 1);
    arg0->n8 = acquire_render_record_node(
        *((void **)(((u8 *)(*((void **)(((u8 *)(*((void **)(s0 + 12)))) + 0x1C)))) + 0x14)), 0.0f);
    s0 = g_mode_reset_word_00428388;
    a = *((s32 *)(s0 + 0x10));
    D_004282F8 = a;
    D_00428300 = 0x1000;
    D_004282FC = 0;
    set_resource_translation_context(a, 0x1000);
    D_00427EB8 = 0;
    i = 0;
    p = (s32 *)arg0;
    do {
        if (((void *)p[3]) != 0)
            collect_render_node_graph(p[3], 1);
        i++;
        p++;
    } while (i < 4);
    *(((u8 *)arg0) + 0x69) |= 3;
    arg0->n0xC = build_render_node_from_source(
        *((void **)(((u8 *)(*((void **)(((u8 *)(*((void **)(s0 + 12)))) + 0x14)))) + 8)), 0.0f);
    arg0->n0x10 = acquire_render_record_node(
        *((void **)(((u8 *)(*((void **)(((u8 *)(*((void **)(s0 + 12)))) + 0x1C)))) + 0xC4)), 0.0f);
    arg0->n0x14 = acquire_render_record_node(
        *((void **)(((u8 *)(*((void **)(((u8 *)(*((void **)(s0 + 12)))) + 0x1C)))) + 0xAC)), 0.0f);
    arg0->n0x18 = acquire_render_record_node(
        *((void **)(((u8 *)(*((void **)(((u8 *)(*((void **)(s0 + 12)))) + 0x1C)))) + 0xB4)), 0.0f);
    s0 = g_mode_reset_word_00428388;
    a = *((s32 *)(s0 + 0x10));
    D_004282F8 = a;
    D_00428300 = 0x1000;
    D_004282FC = 0;
    set_resource_translation_context(a, 0x1000);
    D_00427EB8 = 0;
    if (arg0->n0x34)
        collect_render_node_graph(arg0->n0x34, 1);
    arg0->n0x34 = acquire_render_record_node(
        *((void **)(((u8 *)(*((void **)(((u8 *)(*((void **)(s0 + 12)))) + 0x1C)))) + 0x44)), 0.0f);
    if (arg0->n0x38)
        collect_render_node_graph(arg0->n0x38, 1);
    arg0->n0x38 = acquire_render_record_node(
        *((void **)(((u8 *)(*((void **)(((u8 *)(*((void **)(s0 + 12)))) + 0x1C)))) + 0x50)), 0.0f);
    if (((void *)arg0->n0x3C) != 0) {
        collect_render_node_graph(arg0->n0x3C, 1);
        arg0->n0x3C = 0;
    }
    if (arg0->n0x40)
        collect_render_node_graph(arg0->n0x40, 1);
    arg0->n0x40 = acquire_render_record_node(
        *((void **)(((u8 *)(*((void **)(((u8 *)(*((void **)(s0 + 12)))) + 0x1C)))) + 0x78)), 0.0f);
    func_001F3620(5, 0);
    func_001F3600(10, 0);
}
