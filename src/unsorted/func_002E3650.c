#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Node {
    u8 unknown_00[0x30];
    u8 *state;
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
    u8 unknown_2E0[8];
    Node *arrows[2];
    u8 unknown_2F0[0x88];
    void (*update)(void);
    u8 unknown_37C[0x20];
    void (*draw)(void);
    void (*finish)(void);
    u8 unknown_3A4[0x10];
    s32 state;
    u8 unknown_3B8[0xC];
    s32 fade_state;
    s32 fade_count;
    u8 unknown_3CC[0x74];
    s32 selected;
} Scene;

typedef struct Settings {
    s16 unknown_00[13];
    s16 selected;
} Settings;

extern Scene *g_mode_reset_word_00428500;
extern Settings D_00496098;
extern u16 D_0058664E[];
extern u16 D_00586652[];
extern u16 D_005866B2[];
extern u16 D_00586706[];
extern u16 D_0058670A[];
extern u16 D_0058676A[];
extern f32 D_004960D0[];
extern u8 *D_004282F8;
extern s32 D_004282FC;
extern s32 D_00428300;
extern s32 g_mode_render_context_reset_word_00427EB8;
extern void set_render_record_value(Node *, s32, f32);
extern s32 func_00145200(s32, s32, f32);
extern s32 func_00145040(s32, s32, s32, s32);
extern void func_002E6BD0(void);
extern void func_002E27B0(void);
extern void func_002DED40(void);
extern void func_002DDC20(void);
extern void begin_fade_decrement_with_callbacks(s32, s32, s32);
extern void push_render_state_record(s32);
extern void pop_render_state_record(void);
extern void apply_render_position_vector(f32 *);
extern void set_resource_translation_context(u8 *, s32);
extern void advance_render_animation_node(Node *, f32);
extern void collect_render_queue_records(Node *);

static inline void play_sound(s32 route, s32 id)
{
    func_00145200(route, 0, D_004960D0[0]);
    if (!(D_004960D0[0] <= 0.0f))
        func_00145040(route, 0, id, 0);
}

static inline void use_textures(u8 *textures, s32 flags)
{
    D_004282F8 = textures;
    D_004282FC = 0;
    D_00428300 = flags;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

static inline void draw_node(Node *node, Scene *scene, f32 *position, f32 *color)
{
    push_render_state_record(0);
    push_render_state_record(0);
    if (position != 0)
        apply_render_position_vector(position);
    use_textures(scene->textures, 0);
    advance_render_animation_node(node, 1.0f);
    pop_render_state_record();
    if (color != 0)
        vu_copy(node->state + 0x50, color);
    collect_render_queue_records(node);
    pop_render_state_record();
}

static inline s32 get_repeats(void)
{
    return D_00586652[0] | D_005866B2[0] | (D_0058670A[0] | D_0058676A[0]);
}

static inline void set_cursor(f32 *position, s32 selected)
{
    if (selected == 0) {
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

void func_002E3650(void)
{
    f32 position[4];
    Settings *settings = &D_00496098;
    Scene *scene = g_mode_reset_word_00428500;
    s32 buttons = D_0058664E[0] | D_00586706[0];
    s32 repeats = get_repeats();
    s32 i;

    if (repeats & 0x50) {
        scene->selected++;
        scene->selected &= 1;
        settings->selected = scene->selected;
        for (i = 0; i < 2; i++) {
            set_render_record_value(scene->labels[i], 1, 0.0f);
            set_render_record_value(scene->values[i], 1, 0.0f);
        }
        set_render_record_value(scene->arrows[0], 1, 0.0f);
        set_render_record_value(scene->arrows[1], 1, 0.0f);
        set_render_record_value(scene->cancel, 1, 0.0f);
        set_render_record_value(scene->cursor, 1, 0.0f);
    }
    set_cursor(position, scene->selected);
    set_cursor(position, scene->selected);
    if (buttons & 0x1000) {
        play_sound(0, 3);
        set_render_record_value(scene->cancel, 1, 0.0f);
        scene->state = 0;
        scene->update = func_002E27B0;
        func_002E6BD0();
        begin_fade_decrement_with_callbacks(-1, 0, 0);
        scene->fade_count = 0;
        scene->fade_state = 0;
        scene->draw = func_002DED40;
        scene->finish = func_002DDC20;
    }
    draw_node(scene->cursor, g_mode_reset_word_00428500, position, 0);
}
