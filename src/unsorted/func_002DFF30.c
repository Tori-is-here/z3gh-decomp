#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct NodeRecord {
    u8 unknown_00[0x50];
    f32 color[4];
} NodeRecord;

typedef struct Node {
    u8 unknown_00[0x10];
    NodeRecord *record;
} Node;

typedef struct Scene {
    u8 unknown_000[0x14];
    void *resource;
    u8 unknown_018[0x264];
    Node *nodes[2];
    u8 unknown_284[0x124];
    s32 selection;
} Scene;

extern Scene *g_mode_reset_word_00428500;
extern void *D_004282F8;
extern s32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern void advance_render_animation_node(void *, f32);
extern void apply_render_position_vector(f32 *);
extern void collect_render_queue_records(void *);
extern void pop_render_state_record(void);
extern void push_render_state_record(s32);
extern void set_resource_translation_context(void *, s32);

static inline void use_textures(void *textures, s32 flags)
{
    D_004282F8 = textures;
    D_004282FC = 0;
    D_00428300 = flags;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

static inline void set_node_color(Node *node, f32 *color)
{
    if (color != NULL)
        vu_copy(node->record->color, color);
}

static inline void draw_node(Scene *scene, Node *node, f32 *position, f32 *color)
{
    push_render_state_record(0);
    push_render_state_record(0);
    if (position != NULL)
        apply_render_position_vector(position);
    use_textures(scene->resource, 0);
    advance_render_animation_node(node, 1.0f);
    pop_render_state_record();
    collect_render_queue_records(node);
    set_node_color(node, color);
    pop_render_state_record();
}

/* Draws the two marks at the chosen row of a menu. */
void func_002DFF30(void)
{
    Scene *scene = g_mode_reset_word_00428500;
    f32 positions[2][4];
    s32 table[2][3] = {{38, 80, 80}, {158, 245, 330}};
    s32 i;
    positions[0][0] = table[0][scene->selection];
    positions[0][1] = table[1][scene->selection];
    positions[0][2] = 0.0f;
    positions[0][3] = 1.0f;
    positions[1][0] = 193.0f;
    positions[1][1] = table[1][scene->selection];
    positions[1][2] = 0.0f;
    i = 0;
    positions[1][3] = 1.0f;
    while (i < 2) {
        draw_node(g_mode_reset_word_00428500, scene->nodes[i], positions[i], NULL);
        i++;
    }
}
