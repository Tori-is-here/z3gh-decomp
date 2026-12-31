#include "m2c_prelude.h"

typedef struct Texture {
    u8 unknown_00[0x10];
    s16 width, height;
} Texture;

typedef struct TextureBank {
    u8 unknown_00[0x14];
    s32 offsets;
    s32 first;
} TextureBank;

typedef struct Sprite {
    u8 unknown_00[8];
    s32 is_changed;
    u8 unknown_0C[4];
    TextureBank *bank;
    u8 unknown_14[4];
    s16 texture;
    u8 unknown_1A[0x16];
    f32 left, top, right, bottom;
    f32 u0, v0, u1, v1;
} Sprite;

typedef struct Node {
    void *track;
    u8 unknown_04[0xC];
    f32 time;
    u8 unknown_14[0x1C];
    Sprite *sprite;
} Node;

typedef struct Bank {
    u8 unknown_00[0x1C];
    void **tracks;
} Bank;

typedef struct Context {
    u8 unknown_00[8];
    Bank *bank;
    void *textures;
} Context;

typedef struct Panel {
    s8 state;
    u8 unknown_01[6];
    u8 side;
    u8 unknown_08[0x20];
    void *text;
    u8 unknown_2C[0xC];
    Node *background;
    Node *frame;
    Node *shadow;
    Node *title;
    Node *footer;
    Node *portrait;
    Node *cursor;
    u8 unknown_54[8];
    f32 brightness;
    f32 target;
    f32 speed;
} Panel;

typedef struct Vector {
    f32 x, y, z, w;
} Vector;

typedef struct State {
    Vector position;
    f32 color[4];
    f32 unknown_20[4];
    f32 scale[4];
    f32 unknown_40[4];
} State;

extern Context *g_mode_reset_word_004283B0;
extern void *D_004282F8;
extern s32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern f32 D_0042803C;
extern void set_resource_translation_context(void *, s32);
extern void advance_render_animation_node(Node *, f32);
extern void collect_render_queue_records(Node *);
extern void func_00304550(void *, f32, f32);
extern void load_default_render_state_record(State *);
extern void push_render_state_record(void *);
extern void pop_render_state_record(void);
extern void push_render_state_mask(s32, s32);
extern void pop_render_state_mask(void);
extern void update_render_state_record(State *);
extern void sample_render_track_c_from_segment_chain(void *, void *, s32, f32);
extern void sample_render_track_d_from_segment_chain(f32, void *, void *, s32);
extern void sample_render_effect_scale_from_segment_chain(f32, void *, void *, s32);

static inline void use_textures(void *textures, s32 flags)
{
    D_004282F8 = textures;
    D_00428300 = flags;
    D_004282FC = 0;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

static inline void draw_node(Node *node, f32 step)
{
    if (node != NULL) {
        advance_render_animation_node(node, step);
        collect_render_queue_records(node);
    }
}

static inline s32 *get_offsets(TextureBank *bank)
{
    return (s32 *)(bank->offsets + (s32)bank);
}

static inline Texture *get_texture(Sprite *sprite)
{
    TextureBank *bank = sprite->bank;

    return (Texture *)((u8 *)bank + get_offsets(bank)[sprite->texture - bank->first]);
}

static inline void center_sprite(Node *node)
{
    Texture *texture = get_texture(node->sprite);

    node->sprite->left = -(f32)texture->width / 2.0f;
    node->sprite->right = (f32)texture->width / 2.0f;
    node->sprite->top = -(f32)texture->height / 2.0f;
    node->sprite->bottom = (f32)texture->height / 2.0f;
    node->sprite->u0 = 0.0f;
    node->sprite->v0 = 0.0f;
    node->sprite->u1 = texture->width;
    node->sprite->v1 = texture->height;
    node->sprite->is_changed = 1;
}

static inline void fade(Panel *panel)
{
    if (!panel->speed)
        return;
    panel->brightness += panel->speed * D_0042803C;
    if (panel->speed > 0.0f) {
        if (panel->brightness > panel->target) {
            panel->brightness = panel->target;
            panel->speed = 0.0f;
        }
    } else {
        if (panel->brightness < panel->target) {
            panel->brightness = panel->target;
            panel->speed = 0.0f;
        }
    }
}

void func_0027F4B0(Panel *panel)
{
    Context *context = g_mode_reset_word_004283B0;
    s32 side = panel->side;
    f32 sample[8];
    State state;
    Node *nodes[4] = {0};
    f32 step;
    s32 i;
    s32 track;
    Node *title;
    Node *portrait;

    nodes[0] = panel->background;
    nodes[1] = panel->frame;
    nodes[2] = panel->shadow;
    nodes[3] = panel->footer;
    if (panel->state != 5)
        step = 1.0f;
    else
        step = 0.0f;
    use_textures(context->textures, 0x3000);
    fade(panel);
    load_default_render_state_record(&state);
    state.color[0] = state.color[1] = state.color[2] = panel->brightness;
    push_render_state_record(&state);
    for (i = 0; i < 4; i++)
        draw_node(nodes[i], step);
    sample_render_track_c_from_segment_chain(panel->background->track, sample, -1, panel->background->time);
    if (panel->text != NULL)
        func_00304550(panel->text, sample[0], 0.0f);
    title = panel->title;
    if (title != NULL) {
        load_default_render_state_record(&state);
        push_render_state_record(NULL);
        track = side == 0 ? 0xC : 0x18;
        if (panel->state >= 7)
            track += 2;
        sample_render_track_c_from_segment_chain(context->bank->tracks[track], sample, -1, title->time);
        state.position.x = sample[0];
        state.position.y = sample[1];
        state.position.z = sample[2];
        state.position.w = sample[3];
        sample_render_track_d_from_segment_chain(title->time, context->bank->tracks[track], state.color, -1);
        sample_render_effect_scale_from_segment_chain(title->time, context->bank->tracks[track], state.scale,
                                                      -1);
        update_render_state_record(&state);
        advance_render_animation_node(title, step);
        collect_render_queue_records(title);
        pop_render_state_record();
    }
    draw_node(panel->cursor, 1.0f);
    pop_render_state_record();
    portrait = panel->portrait;
    if (portrait == NULL)
        return;
    load_default_render_state_record(&state);
    state.color[0] = state.color[1] = state.color[2] = panel->brightness;
    push_render_state_record(&state);
    track = side == 0 ? 0x67 : 0x68;
    load_default_render_state_record(&state);
    push_render_state_record(NULL);
    sample_render_track_c_from_segment_chain(context->bank->tracks[track], sample, -1, portrait->time);
    state.position.x = sample[0];
    state.position.y = sample[1];
    state.position.z = sample[2];
    state.position.w = sample[3];
    sample_render_track_d_from_segment_chain(portrait->time, context->bank->tracks[track], state.color, -1);
    sample_render_effect_scale_from_segment_chain(portrait->time, context->bank->tracks[track], state.scale,
                                                  -1);
    state.position.x -= side == 0 ? portrait->sprite->left : portrait->sprite->right;
    update_render_state_record(&state);
    if (panel->state <= 6)
        track = 0x64;
    else
        track = side == 0 ? 0x65 : 0x66;
    sample_render_track_c_from_segment_chain(context->bank->tracks[track], sample, -1, portrait->time);
    state.position.x = sample[0];
    state.position.y = sample[1];
    state.position.z = sample[2];
    state.position.w = sample[3];
    sample_render_track_d_from_segment_chain(portrait->time, context->bank->tracks[track], state.color, -1);
    sample_render_effect_scale_from_segment_chain(portrait->time, context->bank->tracks[track], state.scale,
                                                  -1);
    update_render_state_record(&state);
    push_render_state_mask(0, -1);
    advance_render_animation_node(portrait, 1.0f);
    center_sprite(portrait);
    collect_render_queue_records(portrait);
    pop_render_state_mask();
    pop_render_state_record();
    pop_render_state_record();
}
