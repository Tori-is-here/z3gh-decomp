#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Node {
    u8 unknown_00[0x30];
    f32 *state;
} Node;

typedef struct Color {
    f32 r, g, b, a;
} Color;

typedef struct Scene {
    u8 unknown_000[0x14];
    u8 *textures;
    u8 unknown_018[0xBC];
    Node *left_off;
    u8 unknown_0D8[4];
    Node *left_on;
    u8 unknown_0E0[0x18C];
    Node *right_off;
    Node *right_on;
    u8 unknown_274[0x134];
    s32 selection;
    s32 is_second;
    u8 unknown_3B0[4];
    f32 time;
    u8 unknown_3B8[0x28];
    Color low;
    Color high;
} Scene;

extern Scene *g_mode_reset_word_00428500;
extern f32 D_0042803C;
extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern void set_resource_translation_context(u8 *, s32);
extern void push_render_state_record(void *);
extern void pop_render_state_record(void);
extern void advance_render_animation_node(void *, f32);
extern void collect_render_queue_records(void *);
extern void func_002DF310(Color *, Color *);
extern void func_002DF560(Color *, Color *, Color *);

static inline void use_textures(u8 *textures, s32 flags)
{
    D_004282F8 = textures;
    D_004282FC = 0;
    D_00428300 = flags;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

static inline void set_node_color(Node *node, Color *color)
{
    if (color != 0) {
        Color *source = color;
        void *destination = node->state + 20;

        vu_copy(destination, source);
    }
}

static inline void draw_node(Node *node, Color *color)
{
    Scene *scene = g_mode_reset_word_00428500;

    push_render_state_record(0);
    push_render_state_record(0);
    use_textures(scene->textures, 0);
    advance_render_animation_node(node, 1.0f);
    pop_render_state_record();
    set_node_color(node, color);
    collect_render_queue_records(node);
    pop_render_state_record();
}

static inline void set_color(Color *color, f32 r, f32 g, f32 b, f32 a)
{
    color->r = r;
    color->g = g;
    color->b = b;
    color->a = a;
}

static inline void set_alpha(void *color, f32 alpha)
{
    ((f32 *)color)[3] = alpha;
}

void func_002DF940(void)
{
    Scene *scene = g_mode_reset_word_00428500;
    f32 alpha = 0.0f;
    Color other;
    Color mine;
    Color white;
    Color hidden;

    scene->time += D_0042803C;
    if (!(scene->time < 50.0f)) {
        if (!(scene->time < 70.0f))
            alpha = 1.0f;
        else
            alpha = (scene->time - 50.0f) / 20.0f;
    }
    if (alpha <= 0.0f)
        alpha = 0.0f;
    white.r = 1.0f;
    white.g = 1.0f;
    white.b = 1.0f;
    set_color(&mine, 0.39f, 0.47f, 0.2f, 1.0f);
    set_alpha(&mine, alpha);
    white.a = alpha;
    if (scene->is_second == 0) {
        draw_node(scene->left_off, &white);
        draw_node(scene->right_on, &white);
    } else {
        draw_node(scene->right_off, &white);
        draw_node(scene->left_on, &white);
    }
    vu_copy(&mine, &scene->high);
    vu_copy(&hidden, &scene->high);
    vu_copy(&other, &scene->low);
    set_alpha(&mine, alpha);
    other.a = alpha;
    hidden.a = 0.0f;
    switch (scene->selection) {
    case 0:
        func_002DF560(&hidden, &hidden, &hidden);
        func_002DF310(&mine, &mine);
        break;
    case 1:
        func_002DF560(&hidden, 0, &hidden);
        func_002DF310(&other, &mine);
        break;
    case 2:
        func_002DF560(&hidden, &hidden, 0);
        func_002DF310(&mine, &other);
        break;
    }
}
