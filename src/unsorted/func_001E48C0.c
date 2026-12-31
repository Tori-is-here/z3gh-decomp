#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Clip {
    u8 unknown_00[0x10];
    s32 flags;
} Clip;

typedef struct Motion {
    u8 unknown_000[0x408];
    f32 (*matrices)[4][4];
} Motion;

typedef struct Size {
    u8 unknown_00[0xC];
    f32 height;
} Size;

typedef struct Track {
    u8 unknown_00[8];
    s32 length;
    s32 unknown_0C;
} Track;

typedef struct Tracks {
    u8 unknown_00[0x14];
    Track *tracks;
} Tracks;

typedef struct Sample {
    f32 position[4];
    u8 unknown_10[0x30];
} Sample;

typedef struct Actor {
    u8 unknown_0000[0x40];
    f32 position[4];
    u8 unknown_0050[0x10];
    f32 center[4];
    u8 unknown_0070[0x5E0];
    f32 joints[8][4];
    u8 unknown_06D0[0x4A4];
    Clip *clip;
    u8 unknown_0B78[0x10];
    Motion *motion;
    s16 *indices;
    u8 unknown_0B90[0x4];
    f32 *height;
    u8 unknown_0B98[0x1C];
    Size *size;
    u8 unknown_0BB8[0xE4];
    f32 speed;
    u8 unknown_0CA0[0xC];
    s16 state;
    u8 unknown_0CAE[0x6A6];
    struct Actor *opponent;
    u8 unknown_1358[0x44C];
    s32 angle;
    u8 unknown_17A8[0x14];
    s32 unknown_17BC;
    u8 unknown_17C0[0x5C];
    f32 jump_height;
    s16 is_jumping;
    u8 unknown_1822[0x26];
    f32 ground;
    u8 unknown_184C[0x212];
    s8 joint;
    s8 held_joint;
    s32 held_angle;
    s8 is_tracked;
    u8 unknown_1A65[0x1];
    s16 track;
    f32 track_time;
    Tracks *tracks;
    u8 unknown_1A70[0x588];
    s8 unknown_1FF8;
    s8 is_flying;
} Actor;

typedef struct Scene {
    u8 unknown_0000[0x8930];
    f32 speed;
    u8 unknown_8934[0x4];
    s32 phase;
    u8 unknown_893C[0x48];
    s16 event;
} Scene;

extern Scene *g_render_data_base;
extern u8 g_mode_vu_render_state_context_003A7000[];
extern void func_0012EB40(f32, Sample *, Tracks *, s32);
extern void push_vu_register_state(void *);
extern void pop_vu_register_states(s32);
extern void rotate_loaded_vu_matrix_pair_about_y(s32);
extern f32 distance_between_xyz_points(void *, void *);

static inline f32 get_absolute(f32 value)
{
    return value < 0.0f ? -value : value;
}

void func_001E48C0(Actor *actor)
{
    f32 offset[4] __attribute__((aligned(16)));
    Sample sample;
    f32 own[4] __attribute__((aligned(16)));
    f32 other[4] __attribute__((aligned(16)));
    Scene *scene = g_render_data_base;
    f32 step, height, change, difference, limit;

    if (actor->joint >= 0) {
        if (actor->is_tracked) {
            f32 length = actor->tracks->tracks[actor->track].length;

            if (actor->track_time >= length)
                actor->track_time = length - 1.0f;
            func_0012EB40(actor->track_time, &sample, actor->tracks, actor->track);
            push_vu_register_state(actor->motion->matrices[actor->indices[actor->joint]]);
            vu_store_position(offset);
            vu_load_transform(g_mode_vu_render_state_context_003A7000);
            vu_transform_direction(offset, offset);
            pop_vu_register_states(1);
            vu_copy(actor->position, sample.position);
            vu_subtract(actor->position, actor->position, offset);
        } else {
            actor->angle = (actor->opponent->angle + actor->held_angle) & 0xFFFF;
            push_vu_register_state(actor->motion->matrices[actor->indices[actor->joint]]);
            vu_store_position(offset);
            vu_load_transform(g_mode_vu_render_state_context_003A7000);
            rotate_loaded_vu_matrix_pair_about_y(actor->opponent->angle);
            vu_transform_direction(offset, offset);
            pop_vu_register_states(1);
            vu_copy(actor->position, actor->opponent->joints[actor->held_joint]);
            vu_subtract(actor->position, actor->position, offset);
        }
        actor->unknown_17BC = 0;
        return;
    }
    if (scene->event != 0)
        return;
    if (scene->phase != 4 && scene->phase != 3 && scene->phase != 5)
        return;
    if (actor->state == 0x1B || actor->state == 0x1D)
        return;
    step = scene->speed * actor->speed;
    if (actor->clip->flags & 0x40)
        return;
    if (!actor->is_flying)
        return;
    if (actor->opponent->joint >= 0)
        return;
    if (actor->unknown_1FF8 != -1 && actor->opponent->unknown_1FF8 != -1) {
        vu_copy(own, actor->center);
        vu_copy(other, actor->opponent->center);
        if (!actor->is_flying)
            other[1] = actor->opponent->joints[0][1] + *actor->opponent->height;
        height = own[1] - actor->ground;
        if (actor->is_jumping)
            own[1] = actor->jump_height;
        if (actor->opponent->is_jumping)
            other[1] = actor->opponent->jump_height;
        if (height > 125.0f) {
            change = 0.1f * (height - 125.0f) * step;
            actor->position[1] -= change;
            height -= change;
            own[1] -= change;
        }
        if (height < 33.333336f || height > 91.66667f) {
            change = 0.03f * step;
            actor->position[1] -= change;
            own[1] -= change;
        } else if (height < 50.0f) {
            change = 0.03f * step;
            actor->position[1] += change;
            own[1] += change;
        }
        if (actor->unknown_1FF8 != -1 && actor->opponent->unknown_1FF8 != -1) {
            difference = other[1] - own[1];
            vu_copy(own, actor->joints[0]);
            vu_copy(other, actor->opponent->joints[0]);
            other[1] = 0.0f;
            own[1] = 0.0f;
            limit = 0.75f * distance_between_xyz_points(own, other) - 8.0f;
            limit = 0.0f > limit ? 0.0f : limit;
            if (get_absolute(difference) > limit) {
                limit = difference > 0.0f ? -limit : limit;
                change = 0.2f * (difference + limit);
                actor->position[1] += change * step;
            }
        }
        if (actor->state != 0x10 && actor->state != 0x14 && actor->state != 0x16) {
            f32 ground = actor->ground;
            f32 lowest = 0.9f * actor->size->height;

            if (actor->position[1] - ground < lowest)
                actor->position[1] = ground + lowest;
        }
    }
}
