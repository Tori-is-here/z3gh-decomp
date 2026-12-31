#include "m2c_prelude.h"
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

typedef struct Render {
    u8 unknown_0000[0x8930];
    f32 step;
    u8 unknown_8934[4];
    s32 mode;
    u8 unknown_893C[0x48];
    s16 is_demo;
} Render;

typedef struct Actor {
    u8 unknown_0000[0xCAC];
    s16 action;
    u8 unknown_0CAE[0x6A2];
    s32 index;
    u8 unknown_1354[0x468];
    f32 strain;
    u8 unknown_17C0[0x120];
    s32 hand;
    u8 unknown_18E4[0x104];
    s16 flags[5];
    u8 unknown_19F2[0x66];
    s16 effect;
    s16 is_effect_done;
    u8 unknown_1A5C[0x5A3];
    s8 is_locked;
    s8 is_bound;
    u8 unknown_2001[0xB];
    s8 is_straining;
} Actor;

typedef struct Events {
    u8 unknown_000[0x1AE];
    s8 face;
    s8 eyes;
    s8 mouth;
    u8 unknown_1B1[7];
    f32 strain;
    u8 unknown_1BC[8];
    s16 flags;
    u8 unknown_1C6[2];
    s16 sound_count;
    s16 sounds[7];
    s16 action_count;
    s16 action;
    s16 event_count;
    s16 events[7];
    s16 own_event_count;
    s16 own_events[7];
    s16 change_count;
    s16 changes[23];
    s16 scene_count;
    s16 scenes[7];
    s16 has_resource;
    s16 resource;
    s16 has_track;
    s16 track;
} Events;

typedef struct Info {
    u8 unknown_00[0x20];
    s32 count;
} Info;

typedef struct Slot {
    s32 value;
    s32 unknown_04;
} Slot;

typedef struct Material {
    Info *info;
    s32 unknown_04;
    Slot slots[1];
} Material;

typedef struct Node {
    Material *material;
} Node;

typedef struct Slots {
    u8 unknown_00[0x14];
    s16 face;
    s16 eyes;
    u8 unknown_18[0xE];
    s16 mouth;
} Slots;

typedef struct Entry {
    s32 unknown_00;
    s32 length;
    s32 unknown_08;
    s32 unknown_0C;
} Entry;

typedef struct Track {
    u8 unknown_00[0x14];
    s32 count;
    Entry *entries;
} Track;

typedef struct Archive {
    u8 unknown_00[0xC];
    Track *tracks[16];
} Archive;

typedef struct Model {
    u8 unknown_00[0x20];
    Archive archive;
} Model;

typedef struct Animation {
    u8 unknown_000[0x2D0];
    Events events;
    u8 unknown_514[0x10];
    void *settings;
    u8 unknown_528[8];
    void *bones;
    u8 unknown_534[4];
    Node *node;
    Slots *slots;
    Model *model;
    u8 unknown_544[4];
    s32 is_held;
    s32 kind;
    u8 unknown_550[0x18];
    Actor *actor;
    u8 unknown_56C[0x9C];
    f32 time;
    u8 unknown_60C[0x34];
    s32 track;
    s32 track_time;
    s32 track_mode;
    f32 speed;
    u8 unknown_650[4];
    f32 blend;
    f32 blend_speed;
    u8 unknown_65C[0xC];
    f32 total;
    s8 is_detached;
    u8 unknown_66D[2];
    s8 has_scene;
    s8 pupil_slot;
    s8 lid_slot;
} Animation;

typedef struct Change {
    Actor *actor;
    s32 value;
} Change;

extern Render *g_render_data_base;
extern void update_character_animation_event_records(Events *, void *, f32);
extern void func_001E6C50(f32, Animation *);
extern void func_001E6570(Animation *, s32);
extern void configure_character_animation_event(Actor *, s32, s32);
extern void dispatch_character_animation_action(Actor *, s32);
extern void dispatch_character_animation_resource_event(Actor *, s32);
extern void func_0024B710(s32, Change);
extern void func_001E01D0(Actor *, s32);
extern void *set_collision_scene_event_ids(s16, const s16 *, s32);
extern void transfer_character_model_motion_matrices(Model *, void *, s32);

static inline s32 has_track(Model *model, s32 selection)
{
    Archive *archive = &model->archive;
    s32 entry = selection & 0xFFFF;
    s32 group = (selection >> 16) - 1;
    Track *track;
    if (group < 0)
        return 0;
    if (group >= 16)
        return 0;
    {
        s32 offset = group * 4;
        track = *(Track **)(offset + (s32)archive + 0xC);
    }
    if (track == 0)
        return 0;
    if (entry >= 0 && entry < track->count && track->entries[entry].length > 0)
        return 1;
    return 0;
}

static inline f32 clamp(f32 value, f32 low, f32 high)
{
    return value > high ? high : value < low ? low : value;
}

/* Moves the animation of a character on by one step and starts the next one when it has ended. */
void update_character_animation_playback(Animation *animation)
{
    Render *render = g_render_data_base;
    Actor *actor;
    Events *events;
    Node *node;
    s32 face, eyes, mouth, count;
    f32 step;
    f32 weight;
    if (animation->is_detached != 0)
        return;
    actor = animation->actor;
    node = animation->node;
    animation->has_scene = 0;
    events = &animation->events;
    if (animation->speed == 0.0f) {
        set_collision_scene_event_ids(0, events->scenes, actor->index);
        return;
    }
    update_character_animation_event_records(events, animation->settings, animation->time);
    if (animation->is_held == 0) {
        actor->is_locked = (events->flags & 0x20) != 0;
        actor->is_bound = (actor->is_bound & ~1) | ((events->flags & 0x20) ? 1 : 0);
        actor->flags[0] = (events->flags & 1) != 0;
        actor->flags[1] = (events->flags & 2) != 0;
        actor->flags[2] = (events->flags & 4) != 0;
        actor->flags[3] = (events->flags & 8) != 0;
        actor->flags[4] = (events->flags & 0x10) != 0;
        if (actor->is_straining == 0 || actor->action != 15) {
            f32 strain = actor->strain;
            if (!(strain < 0.0f)) {
                f32 limit = 1.1f * events->strain;
                strain = MAX(strain, limit);
                actor->strain = strain;
                actor->strain = clamp(strain, 0.0f, 1.0f);
            }
        }
    }
    count = node->material->info->count;
    mouth = events->mouth;
    face = events->face;
    eyes = events->eyes;
    if (mouth >= count)
        mouth = 0;
    if (face >= count)
        face = 0;
    if (eyes >= count)
        eyes = 0;
    if (animation->slots->face >= 0)
        node->material->slots[animation->slots->face].value = face;
    if (animation->slots->eyes >= 0)
        node->material->slots[animation->slots->eyes].value = eyes;
    if (animation->slots->mouth >= 0) {
        if (actor->is_bound != 0 && mouth == 0)
            mouth = actor->hand;
        node->material->slots[animation->slots->mouth].value = mouth;
    }
    if (animation->lid_slot > 0) {
        s32 value = 0;
        switch (animation->kind) {
        case 1:
            value = -(events->eyes == 0x16);
            break;
        case 8:
            value = -(events->eyes == 0x16);
            break;
        }
        node->material->slots[animation->lid_slot].value = value;
    }
    if (animation->pupil_slot > 0)
        node->material->slots[animation->pupil_slot].value = -(events->eyes < 0);
    step = render->step * animation->speed;
    weight = 0.0f;
    if (step > 0.0f) {
        f32 rest = animation->blend - 1.0f;
        rest *= rest;
        weight = rest * (animation->blend * step);
        weight += (1.0f - rest) * animation->blend;
        weight = clamp(weight, 0.0f, 1.0f);
    }
    func_001E6C50(weight, animation);
    if (animation->blend < 1.0f) {
        animation->blend += animation->blend_speed * step;
        if (animation->blend > 1.0f)
            animation->blend = 1.0f;
    }
    animation->total += step;
    if (render->mode == 3 || render->mode == 4 || render->mode == 5 || render->mode == 8) {
        s32 i;
        for (i = 0; i < events->sound_count; i++)
            func_001E6570(animation, events->sounds[i]);
    }
    {
        s32 i;
        for (i = 0; i < events->event_count; i++)
            configure_character_animation_event(actor, 1, events->events[i]);
    }
    {
        s32 i;
        for (i = 0; i < events->own_event_count; i++)
            configure_character_animation_event(actor, actor->index + 2, events->own_events[i]);
    }
    if (events->action_count > 0)
        dispatch_character_animation_action(actor, events->action);
    if (events->has_resource != 0 && g_render_data_base->is_demo == 0)
        dispatch_character_animation_resource_event(actor, events->resource);
    {
        s32 i;
        for (i = 0; i < events->change_count; i++) {
            Change change;
            change.actor = actor;
            change.value = 0;
            func_0024B710(events->changes[i], change);
            if (actor->action == 15 || actor->action == 0x1D || actor->action == 0x32) {
                if (actor->effect > 0 && actor->is_effect_done == 0) {
                    func_001E01D0(actor, actor->effect);
                    actor->is_effect_done = 1;
                }
            }
        }
    }
    if (events->scene_count > 0)
        animation->has_scene = 1;
    set_collision_scene_event_ids(events->scene_count, events->scenes, actor->index);
    if (events->has_track != 0 && g_render_data_base->is_demo == 0) {
        Model *model = animation->model;
        void *bones = animation->bones;
        s32 track = events->track;
        if (animation->is_detached == 0) {
            animation->track = track | 0x10000;
            animation->track_time = 0;
            animation->track_mode = 0;
            if (!has_track(model, animation->track)) {
                if (animation->is_detached == 0) {
                    animation->track = -1;
                    animation->track_time = 0;
                    animation->track_mode = 0;
                }
            } else {
                transfer_character_model_motion_matrices(model, bones, 1);
            }
        }
    }
}
