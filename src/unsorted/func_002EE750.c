#include "m2c_prelude.h"

typedef struct Node {
    u8 unknown_00[0x10];
    f32 time;
} Node;

typedef struct Bank {
    u8 unknown_00[0x1C];
    void **tracks;
} Bank;

typedef struct Record {
    s32 frames;
    u8 unknown_04[0xC];
} Record;

typedef struct MouthTrack {
    u8 unknown_00[0x18];
    Record *records;
} MouthTrack;

typedef struct Work {
    Bank *bank;
    u8 *textures;
    u8 unknown_0008[0x8];
    Node *background;
    Node *nodes[3];
    Node *title;
    Node *footer;
    u8 unknown_0028[0xA4];
    MouthTrack *mouth;
    Node *face;
    f32 value;
    f32 time;
    s32 line;
    s8 is_talking;
    u8 unknown_00E1[0x26];
    u8 count;
    u8 state;
    u8 previous_state;
} Work;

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

extern u8 *D_004282F8;
extern s32 D_004282FC, D_00428300, g_mode_render_context_reset_word_00427EB8;
extern f32 D_0042803C;
extern void set_resource_translation_context(u8 *, s32);
extern void advance_render_animation_node(Node *, f32);
extern void collect_render_queue_records(Node *);
extern void flush_render_queue_records(void);
extern void func_00134600(f32 *, s32);
extern void load_default_render_state_record(State *);
extern void push_render_state_record(void *);
extern void pop_render_state_record(void);
extern void push_render_state_mask(s32, s32);
extern void pop_render_state_mask(void);
extern void update_render_state_record(State *);
extern void sample_render_track_c_from_segment_chain(f32, void *, void *, s32);
extern void sample_render_track_d_from_segment_chain(f32, void *, void *, s32);
extern void sample_render_effect_scale_from_segment_chain(f32, void *, void *, s32);
extern s32 sample_short_time_track_value(f32, void *, s32);
extern void set_render_record_value(Node *, s32, f32);
extern void func_002EDE00(Work *);
extern void func_002EE5E0(Work *, s16);
extern void prepare_dual_context_records(s32);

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
    if (node != NULL) {
        advance_render_animation_node(node, 1.0f);
        collect_render_queue_records(node);
    }
}

static inline s32 get_title_track(Work *work)
{
    switch (work->state) {
    case 1:
        return 0x17;
    case 2:
    case 3:
    case 4:
        return 0x18;
    case 5:
        return 0x19;
    case 6:
        return 0x1A;
    default:
        return -1;
    }
}

static inline void draw_face(Work *work)
{
    Node *face = work->face;

    if (face != NULL) {
        State state;
        Node *owner;
        s32 track;

        load_default_render_state_record(&state);
        push_render_state_record(0);
        owner = work->nodes[1];
        switch (work->state) {
        case 0:
            track = -1;
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 6:
            track = 0x3D;
            break;
        case 5:
            track = 0xA;
            break;
        }
        if (track != -1) {
            f32 sample[8];

            sample_render_track_c_from_segment_chain(owner->time, work->bank->tracks[track], sample, -1);
            state.position.x = sample[0] += -507.0f;
            state.position.y = sample[1] += -329.0f;
            state.position.z = sample[2];
            state.position.w = sample[3];
            sample_render_track_d_from_segment_chain(owner->time, work->bank->tracks[track], state.color, -1);
            sample_render_effect_scale_from_segment_chain(owner->time, work->bank->tracks[track], state.scale,
                                                          -1);
            update_render_state_record(&state);
            if (work->is_talking)
                work->time += D_0042803C;
            if (work->is_talking && !((f32)work->mouth->records[work->line].frames < work->time)) {
                switch (sample_short_time_track_value(work->time, work->mouth, work->line)) {
                case 1:
                    work->value = 0.0f;
                    break;
                case 2:
                    work->value = 1.0f;
                    break;
                case 3:
                    work->value = 2.0f;
                    break;
                case 4:
                    work->value = 3.0f;
                    break;
                case 5:
                    work->value = 4.0f;
                    break;
                case 0:
                    work->value = 5.0f;
                    break;
                }
            } else {
                work->value = 5.0f;
            }
            set_render_record_value(face, 1, work->value);
            advance_render_animation_node(face, 0.0f);
            collect_render_queue_records(face);
        }
        pop_render_state_record();
    }
}

void func_002EE750(Work *work)
{
    State state;
    Node *nodes[4] = {work->nodes[0], work->nodes[1], work->nodes[2], work->footer};
    Node *title;
    s32 i, j;

    use_textures(work->textures, 0x7000);
    draw_node(work->background);
    flush_render_queue_records();
    func_00134600(NULL, 0);
    use_textures(work->textures, 0x7000);
    for (i = 0; i < 4; i++)
        draw_node(nodes[i]);
    title = work->title;
    if (work->state != work->previous_state) {
        work->previous_state = work->state;
        if (title != NULL)
            title->time = D_0042803C;
    }
    if (title != NULL) {
        s32 track;

        load_default_render_state_record(&state);
        push_render_state_record(0);
        track = get_title_track(work);
        if (track != -1) {
            f32 sample[8];

            sample_render_track_c_from_segment_chain(title->time, work->bank->tracks[track], sample, -1);
            state.position = *(Vector *)sample;
            sample_render_track_d_from_segment_chain(title->time, work->bank->tracks[track], state.color, -1);
            sample_render_effect_scale_from_segment_chain(title->time, work->bank->tracks[track], state.scale,
                                                          -1);
        }
        update_render_state_record(&state);
        push_render_state_mask(0, -1);
        advance_render_animation_node(title, 1.0f);
        collect_render_queue_records(title);
        pop_render_state_record();
        pop_render_state_mask();
    }
    draw_face(work);
    if (work->state >= 5)
        return;
    set_resource_translation_context(work->textures, 0x7000);
    for (j = 0; j < work->count; j++)
        func_002EE5E0(work, j);
    func_002EDE00(work);
    prepare_dual_context_records(2);
}
