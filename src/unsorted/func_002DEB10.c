#include "m2c_prelude.h"
#include "vector4.h"
#include "vu_inline.h"

typedef struct Node {
    u8 unknown_00[0x30];
    u8 *material;
} Node;

typedef struct Scene {
    u8 unknown_000[0x14];
    u8 *resource;
    u8 unknown_018[0x29C - 0x18];
    Node *panels[2];
    Node *cursors[2];
    u8 unknown_2AC[0x370 - 0x2AC];
    void (*callback)(void);
} Scene;

typedef struct Settings {
    u8 unknown_00[0x1C];
    s16 side;
    u8 unknown_1E[6];
    s32 x;
    s32 y;
} Settings;

typedef struct Pad {
    u16 buttons;
    u8 unknown_02[0xB6];
} Pad;

extern u8 D_00496098[];
extern u8 D_0058664C[];
extern Scene *g_mode_reset_word_00428500;
extern u8 *D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern s32 g_mode_render_context_reset_word_00427EB8;
extern void push_render_state_record(void *);
extern void pop_render_state_record(void);
extern void apply_render_position_vector(f32 *);
extern void set_resource_translation_context(u8 *, s32);
extern void advance_render_animation_node(Node *, f32);
extern void collect_render_queue_records(Node *);
extern void func_002E3BA0(void);

static inline void set_node_color(Node *node, f32 *color)
{
    if (color != NULL)
        vu_copy(node->material + 0x50, color);
}

static inline u8 *get_resource(Scene *scene)
{
    return scene->resource;
}

static inline void draw_node(Scene *scene, f32 *color, Node *node, f32 *position)
{
    u8 *resource;

    push_render_state_record(0);
    push_render_state_record(0);
    if ((s32)position != 0)
        apply_render_position_vector(position);
    resource = get_resource(scene);
    D_004282F8 = resource;
    D_004282FC = 0;
    D_00428300 = 0;
    set_resource_translation_context(resource, 0);
    g_mode_render_context_reset_word_00427EB8 = 0;
    advance_render_animation_node(node, 1.0f);
    pop_render_state_record();
    set_node_color(node, color);
    collect_render_queue_records(node);
    pop_render_state_record();
}

static inline u16 get_second_buttons(void)
{
    Pad *pads = (Pad *)D_0058664C;
    return pads[1].buttons;
}

static inline u16 get_first_buttons(void)
{
    return ((Pad *)D_0058664C)[0].buttons;
}

static inline void set_position(f32 *position, Settings *settings)
{
    position[0] = settings->x;
    position[1] = settings->y;
    position[2] = 0.0f;
    position[3] = 1.0f;
}

/* Draws the panel and the cursor of the chosen side. */
void func_002DEB10(void)
{
    u16 first;
    Scene *scene;
    f32 position[4];
    Vector4 color;
    Settings *settings = (Settings *)D_00496098;

    scene = g_mode_reset_word_00428500;
    set_position(position, settings);
    settings = (Settings *)D_00496098;
    first = get_first_buttons();
    if ((get_second_buttons() | first) & 0x2000) {
        if (scene->callback == func_002E3BA0) {
            color.color.r = 0.5f;
            color.color.a = 1.0f;
            color.color.g = 0.5f;
            color.color.b = 0.5f;
        } else {
            f32 one = 1.0f;
            color.color.r = one;
            color.color.g = one;
            color.color.b = one;
            color.color.a = one;
        }
        *(s32 *)&color.v[3] = 0x3F800000; /* 1.0f */
        draw_node(g_mode_reset_word_00428500, color.v, scene->panels[settings->side], 0);
    } else {
        draw_node(scene, 0, scene->panels[settings->side], 0);
    }
    draw_node(g_mode_reset_word_00428500, 0, scene->cursors[settings->side], position);
}
