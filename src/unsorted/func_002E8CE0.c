#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Vector {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Vector;
typedef struct NodeState {
    u8 unknown_00[0x50];
    Vector color;
} NodeState;
typedef struct Node {
    u8 unknown_00[0x30];
    NodeState *state;
} Node;
typedef struct Scene {
    u8 unknown_000[0x14];
    void *resource;
    u8 unknown_018[0x44];
    Node *first_node;
    Node *second_node;
    u8 unknown_064[0x30C];
    void (*draw_first)(void);
    void (*draw_third)(void);
    u8 unknown_378[0x14];
    void (*draw_second)(void);
    u8 unknown_390[4];
    void (*draw_fourth)(void);
} Scene;
typedef struct Settings {
    u8 unknown_00[0x1C];
    s16 render_word;
} Settings;
extern Scene *g_mode_reset_word_00428500;
extern void *D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern s32 g_mode_render_context_reset_word_00427EB8;
extern void push_render_state_record(void *);
extern void pop_render_state_record(void);
extern void apply_render_position_vector(Vector *);
extern void set_resource_translation_context(void *, s32);
extern void advance_render_animation_node(Node *, f32);
extern void collect_render_queue_records(Node *);
extern Settings D_00496098;
extern u16 D_0058664E[];
extern u16 D_00586706[];
extern void set_render_runtime_word_00231E00(s32);
extern void func_002BD7D0(s64, s32);
extern void func_002DFCD0(void);
extern void func_002DF940(void);
extern void func_002DF700(void);
extern void flush_render_queue_records(void);

static inline void use_resource(void *resource)
{
    D_004282F8 = resource;
    D_004282FC = 0;
    D_00428300 = 0;
    set_resource_translation_context(resource, 0);
}

static inline void render_node(Node *node, Vector *position, Vector *color)
{
    Scene *scene = g_mode_reset_word_00428500;

    push_render_state_record(0);
    push_render_state_record(0);
    if (position != 0)
        apply_render_position_vector(position);
    use_resource(scene->resource);
    g_mode_render_context_reset_word_00427EB8 = 0;
    advance_render_animation_node(node, 1.0f);
    pop_render_state_record();
    if (color != 0)
        vu_copy(&node->state->color, color);
    collect_render_queue_records(node);
    pop_render_state_record();
}

static inline void draw_part(void (*draw)(void))
{
    if (draw != 0)
        draw();
}

void func_002E8CE0(void)
{
    Settings *settings = &D_00496098;
    Scene *scene = g_mode_reset_word_00428500;

    if ((D_0058664E[0] | D_00586706[0]) & 1) {
        func_002BD7D0((s64)0x40001 << 32, 3);
        return;
    }
    set_render_runtime_word_00231E00(settings->render_word);
    draw_part(scene->draw_first);
    draw_part(scene->draw_second);
    draw_part(scene->draw_third);
    draw_part(scene->draw_fourth);
    func_002DFCD0();
    func_002DF940();
    func_002DF700();
    render_node(scene->first_node, 0, 0);
    render_node(scene->second_node, 0, 0);
    flush_render_queue_records();
}
