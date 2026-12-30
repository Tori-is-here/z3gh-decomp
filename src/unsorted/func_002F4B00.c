#include "m2c_prelude.h"

typedef struct {
    s32 pad0;
    s32 node;
    s32 pad8;
    s32 c;
    s32 pad10[2];
    s8 *info;
    s32 pad1c[3];
    s32 a[4];
    s32 b[4];
    s32 pad48;
    s16 *lim;
    struct { s32 pad[7]; s32 *tbl; } *res;
    s32 ctx;
} Obj;

s32 acquire_render_record_node(s32 n, f32 f);
void advance_render_animation_node(s32 n, f32 f);
void collect_render_node_graph(s32 n, s32 m);
void set_resource_translation_context(s32 a, s32 b);
extern s8 D_00410690[];
extern s32 D_00427EB8;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern Obj *D_00428538;

void func_002F4B00(void)
{
    Obj *o;
    s32 s2;
    s32 s3;
    s32 s1;
    s32 idx;
    s16 *lim;
    s32 ctx;
    Obj *p;
    p = D_00428538;
    p->c = 2;
    s1 = p->c;
    o = D_00428538;
    s2 = p->info[2];
    s3 = p->info[1];
    if (o->node != 0) {
        collect_render_node_graph(o->node, 1);
        o->node = 0;
    }
    idx = s2 + s3 * 8;
    lim = o->lim;
    if (0.75f * o->a[s2] < lim[8] || 0.75f * o->b[s2] < lim[9]) {
        idx += 4;
    }
    o->node = acquire_render_record_node(o->res->tbl[D_00410690[idx] + s1], 0.0f);
    ctx = o->ctx;
    D_004282F8 = ctx;
    D_00428300 = 0x05000000;
    D_004282FC = 0;
    set_resource_translation_context(ctx, 0x05000000);
    D_00427EB8 = 0;
    advance_render_animation_node(o->node, 0.0f);
}
