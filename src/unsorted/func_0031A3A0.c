#include "m2c_prelude.h"
#include "task_callback.h"

typedef struct { s32 pad[5]; struct { s32 pad; s32 v; } *p14; } Src;
typedef struct { Src *src; s32 a; s32 node; f32 t; } Sub;
typedef struct { u8 pad[0x1C]; void *cb; u8 pad2[0x10]; Sub s; } Obj;

void advance_render_animation_node(s32, f32);
s32 build_render_node_from_source(s32, f32);
void collect_and_render_records_for_node(s32);
void collect_render_node_graph(s32, s32);
void set_resource_translation_context(s32, s32);
extern s32 D_00427EB8;
extern f32 D_0042803C;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern void func_0031A270();

extern s32 D_00428580, D_0042857C; extern s32 query_sofdec_playback_state(s32);
void func_0031A3A0(Obj *arg0)
{
    Sub *s = &arg0->s;
    s32 node = arg0->s.node;
    s32 a = arg0->s.a;
    f32 f;
    D_004282F8 = a;
    D_00428300 = 0x3000;
    D_004282FC = 0;
    set_resource_translation_context(a, 0x3000);
    D_00427EB8 = 0;
    if (((void *)node) != 0) {
        advance_render_animation_node(node, 1.0f);
        collect_and_render_records_for_node(node);
    }
    f = s->t + D_0042803C;
    s->t = f;
    if (f < 77.0f) {
        return;
    }
    if (D_00428580 == 0) {
        return;
    }
    if (query_sofdec_playback_state(D_0042857C) == 1) {
        return;
    }
    if (s->node != 0)
        collect_render_node_graph(s->node, 1);
    s->node = build_render_node_from_source(s->src->p14->v, 0.0f);
    set_task_callback(arg0, func_0031A270);
}
