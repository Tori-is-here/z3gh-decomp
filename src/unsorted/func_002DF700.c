#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Vector {
    f32 x, y, z, w;
} Vector;

typedef struct NodeRecord {
    u8 unknown_00[0x50];
    f32 color[4];
} NodeRecord;

typedef struct Node {
    u8 unknown_00[0x30];
    NodeRecord *record;
} Node;

typedef struct Scene {
    u8 unknown_000[0x14];
    u8 *resource;
    u8 unknown_018[0x108];
    Node *nodes[8][10];
    u8 unknown_260[0x134];
    void (*callback)(void);
    u8 unknown_398[0x14];
    s32 selection;
    u8 unknown_3B0[0x1C];
    f32 time;
} Scene;

extern Scene *g_mode_reset_word_00428500;
extern u8 D_0046A5B0[];
extern const s8 D_0040FD50[];
extern f32 D_0042803C;
extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern void func_002DFF30(void);
extern void push_render_state_record(s32);
extern void pop_render_state_record(void);
extern void apply_render_position_vector(const f32 *);
extern void set_resource_translation_context(u8 *, s32);
extern void advance_render_animation_node(Node *, f32);
extern void collect_render_queue_records(Node *);

static inline void set_node_color(Node *node, f32 *color)
{
    if (color != NULL)
        vu_copy(node->record->color, color);
}

static inline void use_textures(u8 *textures, s32 flags)
{
    D_004282F8 = textures;
    D_004282FC = 0;
    D_00428300 = flags;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

static inline void draw_node(Node *node, f32 *position, f32 *color)
{
    Scene *scene = g_mode_reset_word_00428500;

    push_render_state_record(0);
    push_render_state_record(0);
    if (position != NULL)
        apply_render_position_vector(position);
    use_textures(scene->resource, 0);
    advance_render_animation_node(node, 1.0f);
    pop_render_state_record();
    set_node_color(node, color);
    collect_render_queue_records(node);
    pop_render_state_record();
}

static inline s32 find_picture(s8 code)
{
    s32 i;

    for (i = 0; i < 10; i++) {
        if (D_0040FD50[i] == code)
            return i;
    }
    return 0;
}

static inline void set_vector(Vector *vector, f32 x, f32 y, f32 z, f32 w)
{
    vector->x = x;
    vector->y = y;
    vector->z = z;
    vector->w = w;
}

static inline void copy(void *a, void *dst)
{
    asm volatile {
        lqc2 vf1, 0(a)
        sqc2 vf1, 0(dst)
    }
}

static inline void get_place(s32 index, f32 *place)
{
    f32 places[8][4] = {
        {378.0f, 125.0f}, {545.0f, 125.0f}, {378.0f, 159.0f}, {545.0f, 159.0f},
        {545.0f, 209.0f}, {545.0f, 242.0f}, {545.0f, 274.0f}, {545.0f, 307.0f},
    };

    copy(places[index], place);
}

/* Fades in the pictures of the eight button settings. */
void func_002DF700(void)
{
    Scene *scene = g_mode_reset_word_00428500;
    const s8 *row = (s8 *)D_0046A5B0 + scene->selection * 10 + 0x2BAD2;
    f32 color[4];
    f32 position[4];
    s32 i;

    scene->time += D_0042803C;
    if (scene->time < 50.0f)
        return;
    scene->callback = func_002DFF30;
    set_vector((Vector *)color, 1.0f, 1.0f, 1.0f, 1.0f);
    if (!(scene->time < 60.0f))
        color[3] = 1.0f;
    else
        color[3] = (scene->time - 50.0f) / 10.0f;
    for (i = 0; i < 8; i++) {
        get_place(i, position);
        draw_node(scene->nodes[i][find_picture(row[i + 2])], position, color);
    }
}
