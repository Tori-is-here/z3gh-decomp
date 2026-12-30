#include "results_panel_task.h"

typedef struct tcb_record tcb_record;
typedef struct ResultDrawer ResultDrawer;
struct ResultDrawer {
    PanelState *parent;
    RenderNode *primary;
    RenderNode *plate;
    RenderNode *left_panel;
    RenderNode *right_panel;
    RenderNode *decor;
    u8 pad18[0x18];
    RenderNode *portraits[2];
};

extern tcb_record *D_0054327C[];
extern const char D_00422520[], D_00422530[];
extern void func_0025D2D0(tcb_record *), func_0025C940(tcb_record *), func_0025C8B0(tcb_record *);
extern tcb_record *register_tcb(void (*)(tcb_record *), void (*)(tcb_record *), u32, u32, u32, const char *);
extern void *memset_00125858(void *, int, u32);
extern s32 func_0021EA90(s32);

s32 func_0025F1F0(s32 first, s32 second)
{
    s32 variant;
    PanelAssets *assets = D_00427A04;
    PanelState *parent;
    ResultDrawer *draw;
    u8 *base;
    s32 index;
    if (*((tcb_record **)((u32)D_0054327C))) {
        return 0;
    }
    *((tcb_record **)((u32)D_0054327C)) =
        register_tcb(func_0025D2D0, func_0025C940, 0x5410, 0x1000, 0x02000000, D_00422520);
    parent = (PanelState *)(((u8 *)(*((tcb_record **)((u32)D_0054327C)))) + 0x30);
    memset_00125858(parent, 0, 0x38);
    parent->render_task =
        (PanelRenderTask *)register_tcb(func_0025C8B0, 0, 0x3a30, 0x1000, 0x02000008, D_00422530);
    draw = (ResultDrawer *)(((u8 *)parent->render_task) + 0x30);
    memset_00125858(draw, 0, 0x38);
    draw->parent = parent;
    parent->phase = 0;
    parent->characters[0] = first;
    parent->characters[1] = second;
    base = assets->translation_base;
    D_004282F8 = base;
    D_00428300 = 0x04000000;
    D_004282FC = 0;
    set_resource_translation_context(base, 0x04000000);
    D_00427EB8 = 0;
    index = 0x59 + (find_character_animation_scale_key_index(first) & 1);
    draw->primary = build_render_node_from_source(assets->resources->sources[index], 0.0f);
    draw->plate = build_render_node_from_source(assets->resources->sources[0x36], 0.0f);
    draw->decor = build_render_node_from_source(assets->resources->sources[0x3c], 0.0f);
    draw->left_panel = build_render_node_from_source(assets->resources->sources[0x38], 0.0f);
    draw->right_panel = build_render_node_from_source(assets->resources->sources[0x3a], 0.0f);
    variant = func_0021EA90(first);
    if (variant == -1) {
        variant = 2;
    }
    if (find_character_animation_scale_key_index(first) & 1) {
        index = variant + 0x1d;
    } else {
        index = variant + 0x1a;
    }
    draw->portraits[0] = build_render_node_from_source(assets->resources->sources[index], 0.0f);
    variant = func_0021EA90(second);
    if (variant == -1) {
        variant = 2;
    }
    if (find_character_animation_scale_key_index(first) & 1) {
        index = variant + 0x20;
    } else {
        index = variant + 0x23;
    }
    draw->portraits[1] = build_render_node_from_source(assets->resources->sources[index], 0.0f);
    return 1;
}
