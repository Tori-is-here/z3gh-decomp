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
    u8 unknown_018[0x284];
    Node *labels[2];
    Node *values[2];
    u8 unknown_2AC[0x2C];
    Node *cancel;
    Node *cursor;
    Node *other[4];
    u8 unknown_2F0[0x88];
    void (*update)(void);
    u8 unknown_37C[0x20];
    void (*draw)(void);
    void (*post_draw)(void);
    u8 unknown_3A4[0x10];
    s32 state;
    u8 unknown_3B8[0xC];
    s32 fade_state;
    s32 fade_count;
} Scene;
typedef struct Settings {
    u8 unknown_00[0x1C];
    s16 selection;
} Settings;
extern Scene *g_mode_reset_word_00428500;
extern Settings D_00496098;
extern f32 D_004960D0[];
extern u16 D_0058664E[], D_00586652[], D_005866B2[];
extern u16 D_00586706[], D_0058670A[], D_0058676A[];
extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern void push_render_state_record(void *);
extern void pop_render_state_record(void);
extern void apply_render_position_vector(const f32 *);
extern void set_resource_translation_context(u8 *, s32);
extern void advance_render_animation_node(Node *, f32);
extern void collect_render_queue_records(Node *);
extern void set_render_record_value(Node *, s32, f32);
extern s32 func_00145040(s32, s32, s32, s32 *);
extern s32 func_00145200(s32, s32, f32);
extern void func_002BD7D0(u64, u8);
extern void func_002DDE70(void);
extern void func_002DED40(void);
extern void func_002E27B0(void);
extern void func_002E6BD0(void);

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

static inline void place_cursor(f32 *position, s32 selection)
{
    if (selection == 0) {
        position[0] = 0.0f;
        position[1] = 0.0f;
        position[2] = 0.0f;
        position[3] = 1.0f;
    } else {
        position[0] = 0.0f;
        position[1] = 40.0f;
        position[2] = 0.0f;
        position[3] = 1.0f;
    }
}

void func_002E3910(void)
{
    Settings *settings = &D_00496098;
    Scene *scene = g_mode_reset_word_00428500;
    u32 pressed = D_0058664E[0] | D_00586706[0];
    u32 repeated = D_00586652[0] | D_005866B2[0] | (D_0058670A[0] | D_0058676A[0]);
    f32 position[4];
    s32 i;

    if (pressed & 1) {
        func_002BD7D0(0x40000000040000, 3);
        return;
    }
    if (repeated & 0x50) {
        settings->selection++;
        settings->selection &= 1;
        for (i = 0; i < 2; i++) {
            set_render_record_value(scene->labels[i], 1, 0.0f);
            set_render_record_value(scene->values[i], 1, 0.0f);
        }
        set_render_record_value(scene->other[0], 1, 0.0f);
        set_render_record_value(scene->other[1], 1, 0.0f);
        set_render_record_value(scene->cancel, 1, 0.0f);
        set_render_record_value(scene->cursor, 1, 0.0f);
    }
    place_cursor(position, settings->selection);
    if (pressed & 0x1000) {
        func_00145200(0, 0, D_004960D0[0]);
        if (!(D_004960D0[0] <= 0.0f))
            func_00145040(0, 0, 3, 0);
        set_render_record_value(scene->cancel, 1, 0.0f);
        scene->state = 0;
        scene->update = func_002E27B0;
        func_002E6BD0();
        scene->fade_count = 0;
        scene->fade_state = 0;
        scene->draw = func_002DED40;
        scene->post_draw = func_002DDE70;
    }
    draw_node(scene->cursor, position, 0);
}
