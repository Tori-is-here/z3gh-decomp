#include "m2c_prelude.h"

typedef struct {
    s32 bank;
    s32 kind;
    s32 index;
    s32 unknown_0C;
} NodeSource;

typedef struct {
    u8 unknown_00[0x14];
    s32 *models;
    u8 unknown_18[4];
    s32 *timelines;
} Resource;

typedef struct {
    u8 unknown_0000[0x10EC];
    s32 context_a;
    s32 context_c;
    Resource *resource_a;
    Resource *resource_c;
    u8 unknown_10FC[0x14];
    s32 context_b;
    Resource *resource_b;
} SceneResources;

extern SceneResources *D_00427A04;
extern NodeSource *D_00410610[];
extern s32 D_00427EB8;
extern s32 D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern s32 D_0057E850[];
extern s32 D_0057E854[];
extern void *D_0057E85C[];

extern void *acquire_render_record_node(s32, f32);
extern void *build_render_node_from_source(s32, f32);
extern void collect_render_node_graph(void *node, s32);
extern void set_resource_translation_context(s32, s32);

static inline void select_resources(s32 data, s32 base)
{
    D_004282F8 = data;
    D_004282FC = 0;
    D_00428300 = base;
    set_resource_translation_context(data, base);
    D_00427EB8 = 0;
}

void func_002F3C90(s32 group, s32 entry)
{
    NodeSource *source = &D_00410610[group][entry];
    s32 context = 0;
    Resource *resource = 0;
    s32 base = 0;
    SceneResources *scene = D_00427A04;

    if (source->bank == -1) {
        return;
    }
    if (D_0057E85C[0] != 0) {
        collect_render_node_graph(D_0057E85C[0], 1);
    }
    switch (source->bank) {
    case 0:
        resource = scene->resource_a;
        context = scene->context_a;
        base = 0x04000000;
        break;
    case 1:
        resource = scene->resource_b;
        context = scene->context_b;
        base = 0x04010000;
        break;
    case 2:
        resource = scene->resource_c;
        context = scene->context_c;
        base = 0x04001000;
        break;
    }
    select_resources(context, base);
    switch (source->kind) {
    case 0:
        D_0057E85C[0] = build_render_node_from_source(resource->models[source->index], 0.0f);
        break;
    case 1:
        D_0057E85C[0] = acquire_render_record_node(resource->timelines[source->index], 0.0f);
        break;
    }
    D_0057E850[0] = group;
    D_0057E854[0] = entry;
}
