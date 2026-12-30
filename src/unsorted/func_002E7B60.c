#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct NodeState {
    u8 unknown_00[0x50];
    f32 color[4];
} NodeState;
typedef struct Node {
    u8 unknown_00[0x30];
    NodeState *state;
} Node;
typedef struct Scene {
    u8 unknown_000[0x14];
    u8 *textures;
    u8 unknown_018[0x30];
    Node *node_48;
    Node *node_4C;
    Node *node_50;
    Node *node_54;
    Node *node_58;
    Node *node_5C;
    Node *node_60;
    Node *node_64;
    u8 unknown_068[0x300];
    void *cursor;
    u8 unknown_36C[0xC];
    void (*redraw)(void);
    u8 unknown_37C[0x4];
    void (*animation)(void);
    u8 unknown_384[0x34];
    f32 elapsed;
} Scene;
extern Scene *g_mode_reset_word_00428500;
extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern f32 D_0042803C;
extern void push_render_state_record(void *);
extern void pop_render_state_record(void);
extern void apply_render_position_vector(const f32 *);
extern void set_resource_translation_context(u8 *, s32);
extern void advance_render_animation_node(Node *, f32);
extern void collect_render_queue_records(Node *);
typedef struct Settings {
    u8 unknown_00[0x1C];
    s16 render_word;
} Settings;
extern Settings D_00496098;
extern void set_render_runtime_word_00231E00(s32);
extern void flush_render_queue_records(void);
extern void func_002E20C0(f32 *, f32);
extern void func_002C8490(void *, f32 *);
extern void func_002C84A0(void *, s64);

static inline void use_textures(u8 *textures, s32 flags)
{
    D_004282F8 = textures;
    D_004282FC = 0;
    D_00428300 = flags;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

static inline void set_node_color(Node *node, f32 *color)
{
    if (color != 0)
        vu_copy(node->state->color, color);
}

static inline void draw_node(Node *node, const f32 *position, f32 *color)
{
    Scene *scene = g_mode_reset_word_00428500;

    push_render_state_record(0);
    push_render_state_record(0);
    if (position != 0)
        apply_render_position_vector(position);
    use_textures(scene->textures, 0);
    advance_render_animation_node(node, 1.0f);
    pop_render_state_record();
    set_node_color(node, color);
    collect_render_queue_records(node);
    pop_render_state_record();
}

static inline void slide_out(void)
{
    f32 position[4];
    Scene *scene = g_mode_reset_word_00428500;
    f32 opacity;

    vu_clear(position);
    if (!(scene->elapsed < 7.0f))
        position[0] = -380.0f * (scene->elapsed - 7.0f) / 23.0f;
    if (scene->elapsed < 18.0f)
        opacity = 1.0f - scene->elapsed / 18.0f;
    else
        opacity = 0.0f;
    func_002E20C0(position, opacity);
    scene->elapsed += D_0042803C;
    if (!(scene->elapsed < 30.0f))
        scene->animation = 0;
}

static inline void draw_cursor(void)
{
    f32 position[4];
    Scene *scene = g_mode_reset_word_00428500;

    position[0] = 415.0f;
    position[1] = 380.0f;
    position[2] = 0.0f;
    position[3] = 1.0f;
    func_002C8490(scene->cursor, position);
    func_002C84A0(scene->cursor, -1);
}

void func_002E7B60(void)
{
    Scene *scene = g_mode_reset_word_00428500;
    Settings *settings = &D_00496098;

    set_render_runtime_word_00231E00(settings->render_word);
    draw_node(scene->node_58, 0, 0);
    draw_node(scene->node_48, 0, 0);
    draw_node(scene->node_4C, 0, 0);
    draw_node(scene->node_50, 0, 0);
    draw_node(scene->node_54, 0, 0);
    draw_node(scene->node_64, 0, 0);
    draw_node(scene->node_5C, 0, 0);
    draw_node(scene->node_60, 0, 0);
    slide_out();
    if (scene->redraw != 0)
        scene->redraw();
    draw_cursor();
    flush_render_queue_records();
}
