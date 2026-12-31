#include "m2c_prelude.h"
typedef struct Node Node;

typedef struct RenderState {
    u8 unknown_00[0x1C];
    f32 scale;
    u8 unknown_20[0x30];
} RenderState;

typedef struct Table {
    u8 unknown_000[0x108];
    void *extra;
} Table;

typedef struct Resource {
    u8 unknown_00[0x1C];
    Table *table;
} Resource;

typedef struct Panel {
    Resource *resource;
    u8 *textures;
    Node *background;
    u8 unknown_0C[0x1C];
    Node *extra;
    u8 unknown_2C[0x1C];
    u16 flags;
    u8 unknown_4A[0xE];
    f32 scale;
} Panel;

extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern void set_resource_translation_context(u8 *, s32);
extern void load_default_render_state_record(RenderState *);
extern void push_render_state_record(const RenderState *);
extern void advance_render_animation_node(Node *, f32);
extern void collect_render_queue_records(Node *);
extern void pop_render_state_record(void);
extern void func_00268C60(Panel *), func_00268950(Panel *), func_00268770(Panel *), func_00268370(Panel *);
extern void flush_render_queue_records(void);
extern Node *acquire_render_record_node(void *, f32);

static inline void use_textures(u8 *textures)
{
    D_004282F8 = textures;
    D_00428300 = 0x1000;
    D_004282FC = 0;
    set_resource_translation_context(textures, 0x1000);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

static inline Node *get_extra(Panel *panel, Node *node)
{
    if (node != 0)
        return node;
    node = acquire_render_record_node(panel->resource->table->extra, 0.0f);
    panel->extra = node;
    return node;
}

void func_00268E50(Panel *panel)
{
    RenderState state;
    f32 *scale;
    Node *node;

    use_textures(panel->textures);
    load_default_render_state_record(&state);
    scale = &state.scale;
    *scale = panel->scale;
    push_render_state_record(&state);
    advance_render_animation_node(panel->background, 1.0f);
    collect_render_queue_records(panel->background);
    pop_render_state_record();
    *scale = panel->scale;
    push_render_state_record(&state);
    if (panel->flags & 0x100) {
        func_00268C60(panel);
        func_00268950(panel);
        func_00268770(panel);
        func_00268370(panel);
        node = panel->extra;
        use_textures(panel->textures);
        node = get_extra(panel, node);
        advance_render_animation_node(node, 1.0f);
        collect_render_queue_records(node);
    }
    pop_render_state_record();
    flush_render_queue_records();
}
