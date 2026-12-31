#include "m2c_prelude.h"

typedef struct Node {
    u8 unknown_00[0x10];
    f32 frame;
} Node;

typedef struct Bank {
    u8 unknown_00[0x1C];
    void **timelines;
} Bank;

typedef struct Files {
    Bank *bank;
    u8 *textures;
    u8 unknown_008[0xC];
    Node *background;
    Node *cursor;
    Node *common[3];
    Node *overlay;
    Node *decorations[5];
    u8 unknown_040[0x221];
    u8 count;
    u8 unknown_262[2];
    u8 mode;
    u8 previous_mode;
    u8 unknown_266[0x1E];
    f32 alpha;
} Files;

typedef struct State {
    f32 unknown_00[4];
    f32 position[8];
    f32 scale[8];
} State;

extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300;
extern s32 g_mode_render_context_reset_word_00427EB8;
extern f32 D_0042803C;
extern void advance_render_animation_node(Node *, f32);
extern void apply_render_position_vector(f32 *);
extern void collect_render_queue_records(Node *);
extern void func_0028A9B0(Files *);
extern void func_0028B1A0(Files *, s16);
extern void load_default_render_state_record(State *);
extern void pop_render_state_record(void);
extern void prepare_dual_context_records(s32);
extern void push_render_state_record(State *);
extern void sample_render_effect_scale_from_segment_chain(f32, void *, f32 *, s32);
extern void sample_render_track_c_from_segment_chain(f32, void *, f32 *, s32);
extern void sample_render_track_d_from_segment_chain(f32, void *, f32 *, s32);
extern void set_resource_translation_context(u8 *, s32);
extern void update_render_state_record(State *);

static inline void use_textures(u8 *textures, s32 flags)
{
    D_004282F8 = textures;
    D_00428300 = flags;
    D_004282FC = 0;
    set_resource_translation_context(textures, flags);
    g_mode_render_context_reset_word_00427EB8 = 0;
}

static inline void draw_node(Node *node)
{
    advance_render_animation_node(node, 1.0f);
    collect_render_queue_records(node);
}

void func_0028B880(Files *files)
{
    f32 position[8];
    State state;
    Node *nodes[9] = {0};
    s32 i;
    s32 track;
    Node *node;

    nodes[0] = files->background;
    nodes[1] = files->common[0];
    nodes[2] = files->common[1];
    nodes[3] = files->common[2];
    nodes[4] = files->decorations[0];
    nodes[5] = files->decorations[1];
    nodes[6] = files->decorations[2];
    nodes[7] = files->decorations[3];
    nodes[8] = files->decorations[4];
    use_textures(files->textures, 0x7000);
    for (i = 0; i < 9; i++) {
        node = nodes[i];
        if (node)
            draw_node(node);
    }
    if (files->mode != files->previous_mode && files->previous_mode != 1) {
        Node *restarted[2] = {0};
        s32 j;

        restarted[0] = files->cursor;
        restarted[1] = files->overlay;
        files->previous_mode = files->mode;
        for (j = 0; j < 2; j++)
            if (restarted[j])
                restarted[j]->frame = D_0042803C;
    }
    node = files->cursor;
    if (node) {
        load_default_render_state_record(&state);
        push_render_state_record(NULL);
        switch (files->mode) {
        case 1:
            track = 0x5D;
            break;
        case 3:
            track = 0x5F;
            break;
        case 4:
        case 5:
            track = 0x60;
            break;
        default:
            track = 0x5E;
            break;
        }
        sample_render_track_c_from_segment_chain(node->frame, files->bank->timelines[track], position, -1);
        position[0] = 0.0f;
        position[1] = 0.0f;
        sample_render_track_d_from_segment_chain(node->frame, files->bank->timelines[track], state.position,
                                                 -1);
        sample_render_effect_scale_from_segment_chain(node->frame, files->bank->timelines[track], state.scale,
                                                      -1);
        update_render_state_record(&state);
        apply_render_position_vector(position);
        draw_node(node);
        pop_render_state_record();
    }
    node = files->overlay;
    if (node) {
        load_default_render_state_record(&state);
        push_render_state_record(NULL);
        switch (files->mode) {
        case 1:
            track = 0x1D;
            break;
        case 4:
            track = 0x20;
            break;
        case 5:
            track = 0x1F;
            break;
        default:
            track = -1;
            break;
        }
        if (track != -1) {
            sample_render_track_c_from_segment_chain(node->frame, files->bank->timelines[track], position,
                                                     -1);
            position[0] = 0.0f;
            position[1] = 0.0f;
            sample_render_track_d_from_segment_chain(node->frame, files->bank->timelines[track],
                                                     state.position, -1);
            sample_render_effect_scale_from_segment_chain(node->frame, files->bank->timelines[track],
                                                          state.scale, -1);
            update_render_state_record(&state);
            apply_render_position_vector(position);
        }
        draw_node(node);
        pop_render_state_record();
    }
    func_0028A9B0(files);
    prepare_dual_context_records(2);
    set_resource_translation_context(files->textures, 0x7000);
    switch (files->mode) {
    case 1:
        files->alpha += 0.02f;
        break;
    case 4:
    case 5:
        files->alpha -= 0.05f;
        break;
    default:
        files->alpha = 1.0f;
        break;
    }
    if (files->alpha < 0.0f)
        files->alpha = 0.0f;
    else if (!(files->alpha <= 1.0f))
        files->alpha = 1.0f;
    for (i = 0; i < files->count; i++)
        func_0028B1A0(files, i);
}
