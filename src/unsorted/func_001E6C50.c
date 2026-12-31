#include "m2c_prelude.h"

typedef struct Part {
    u8 unknown_00[0x30];
    s32 keys[3];
    s32 unknown_3C;
} Part;

typedef struct State {
    s32 motion;
    s32 unknown_04;
    f32 time;
    f32 phase;
    Part *parts;
} State;

typedef struct Track {
    u8 unknown_00[0xC];
    s32 is_present;
} Track;

typedef struct Archive {
    u8 unknown_00[0x10];
    s32 count;
    Track *tracks;
} Archive;

typedef struct Model {
    u8 unknown_000[0x414];
    u32 flags;
    s32 part_count;
    State state;
    u8 unknown_430[0x3C];
    Archive *archives[16];
} Model;

typedef struct Character {
    u8 unknown_0000[0xCAC];
    s16 action;
    u8 unknown_0CAE[0x134B];
    s8 is_airborne;
} Character;

typedef struct Settings {
    u8 unknown_00[0x10];
    u32 flags;
} Settings;

typedef struct Animation {
    u8 unknown_000[0x524];
    Settings *settings;
    u8 unknown_528[8];
    void *bones;
    u8 unknown_534[4];
    Model *model;
    u8 unknown_53C[4];
    void *binding;
    u8 unknown_544[4];
    s32 is_held;
    u8 unknown_54C[0x1C];
    Character *character;
    u8 unknown_56C[0x98];
    s32 body_motion;
    f32 body_time;
    u8 unknown_60C[0x18];
    s32 track;
    u8 unknown_628[4];
    s32 face_motion;
    f32 face_time;
    s32 hand_group;
    s32 hand_motion;
    f32 hand_time;
    u8 unknown_640[0x2C];
    s8 is_detached;
} Animation;

extern void apply_motion_object_blend(Model *, f32, f32);
extern s32 install_character_transform_resource_context(Model *);
extern void transfer_character_model_motion_matrices(void *, void *, s32);
extern void update_character_animation_track(Animation *);
extern void update_motion_parameter_sets(Model *, s32);

static inline void set_flags(u64 set, u64 clear, Model *model)
{
    model->flags &= ~clear;
    model->flags |= set;
}

static inline s32 has_motion(Model *model, s32 motion)
{
    s32 group = (motion >> 16) - 1;
    s32 track = motion & 0xFFFF;
    Archive *archive;

    if (group < 0)
        return 0;
    if (group >= 16)
        return 0;
    archive = model->archives[group];
    if (archive == 0)
        return 0;
    if (track >= (archive != 0 ? archive->count : -1))
        return 0;
    if (archive->tracks[track].is_present == 0)
        return 0;
    return 1;
}

static inline void set_motion(Model *model, s32 motion)
{
    State *state = &model->state;
    s32 i;

    if (state->motion != motion) {
        for (i = 0; i < model->part_count; i++) {
            state->parts[i].keys[0] = -1;
            state->parts[i].keys[1] = -1;
            state->parts[i].keys[2] = -1;
        }
        state->phase = -1.0f;
    }
    state->motion = motion;
}

/* Poses a character: the body first, then the face and the hands when they have motions of their own. */
s32 func_001E6C50(f32 weight, Animation *animation)
{
    Model *model = animation->model;
    Character *character = animation->character;

    model->flags &= ~0xC;
    if (animation->is_held != 0 || character->action != 15 || character->is_airborne != 1) {
        if (animation->settings->flags & 8)
            set_flags(8, 0, model);
        else if (!(animation->settings->flags & 4))
            set_flags(4, 0, model);
    }
    set_motion(model, animation->body_motion);
    model->state.time = animation->body_time;
    update_motion_parameter_sets(model, 0);
    if (animation->face_motion >= 0) {
        s32 motion = animation->face_motion | 0x80000;

        if (has_motion(model, motion)) {
            set_motion(model, motion);
            model->state.time = animation->face_time;
            update_motion_parameter_sets(model, 1);
        }
    }
    if (animation->hand_motion >= 0) {
        s32 motion = ((animation->hand_group + 1) << 16) | animation->hand_motion;

        if (has_motion(model, motion)) {
            set_motion(model, motion);
            model->state.time = animation->hand_time;
            update_motion_parameter_sets(model, 1);
        }
    }
    apply_motion_object_blend(model, 0.0f, weight);
    if (animation->track != -2) {
        update_character_animation_track(animation);
        if (animation->is_detached == 0)
            transfer_character_model_motion_matrices(animation->binding, animation->bones, 0);
    }
    return install_character_transform_resource_context(model);
}
