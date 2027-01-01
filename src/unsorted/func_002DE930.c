#include "m2c_prelude.h"
#include "vector4.h"
#include "vu_inline.h"

typedef struct Vector {
    f32 x, y, z, w;
} Vector;

typedef struct Record {
    u8 unknown_00[0x50];
    Vector color;
} Record;

typedef struct Node {
    u8 unknown_00[0x30];
    Record *record;
} Node;

typedef struct Scene {
    u8 unknown_000[0x14];
    u8 *resource;
    u8 unknown_018[0x284];
    Node *background[2];
    Node *foreground[2];
    u8 unknown_2AC[0xF0];
    void (*callback)(void);
    u8 unknown_3A0[0x24];
    f32 time;
} Scene;

typedef struct Settings {
    u8 unknown_00[0x1C];
    s16 index;
    s32 unknown_20;
    s32 x;
    s32 y;
} Settings;

extern f32 D_0042803C;
extern Scene *D_00428500;
extern u8 D_00496098[];
extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300, D_00427EB8;
extern void push_render_state_record(void *);
extern void pop_render_state_record(void);
extern void apply_render_position_vector(void *);
extern void set_resource_translation_context(u8 *, s32);
extern void advance_render_animation_node(Node *, f32);
extern void collect_render_queue_records(Node *);

static inline void set_resource(u8 *resource, s32 mode)
{
    D_004282F8 = resource;
    D_004282FC = 0;
    D_00428300 = mode;
    set_resource_translation_context(resource, mode);
}

static inline void draw_node(Node *node, void *position, void *color)
{
    Scene *scene = D_00428500;

    push_render_state_record(NULL);
    push_render_state_record(NULL);
    if (position != NULL)
        apply_render_position_vector(position);
    set_resource(scene->resource, 0);
    D_00427EB8 = 0;
    advance_render_animation_node(node, 1.0f);
    pop_render_state_record();
    if (color != NULL)
        vu_copy(&node->record->color, color);
    collect_render_queue_records(node);
    pop_render_state_record();
}

static inline s32 get_index(Settings *settings)
{
    return settings->index;
}

static inline void set_white(f32 *color)
{
    color[0] = 1.0f;
    color[1] = 1.0f;
    color[2] = 1.0f;
    color[3] = 1.0f;
}

/* Draws the picture of the current setting, and its frame at the position from the settings, while both
 * fade out within 30 steps. */
void func_002DE930(void)
{
    Vector4 color;
    Vector position;
    Settings *settings = (Settings *)D_00496098;
    Scene *scene = D_00428500;

    position.x = settings->x;
    position.z = 0.0f;
    position.w = 1.0f;
    position.y = settings->y;
    set_white(color.v);

    scene->time = scene->time + D_0042803C;
    if (!(scene->time < 30.0f)) {
        color.color.a = 0.0f;
        scene->callback = NULL;
    } else {
        color.color.a = 1.0f - scene->time / 30.0f;
    }

    draw_node(scene->background[get_index(settings)], NULL, color.v);
    draw_node(scene->foreground[get_index(settings)], &position, color.v);
}
