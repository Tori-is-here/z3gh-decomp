#include "m2c_prelude.h"

typedef struct Motion {
    s32 unknown_00;
    s32 unknown_04;
    s32 length;
    s32 unknown_0C;
} Motion;

typedef struct Archive {
    u8 unknown_00[0x14];
    Motion *motions;
} Archive;

typedef struct Model {
    u8 unknown_000[0x46C];
    Archive *archives[1];
} Model;

typedef struct Settings {
    u8 unknown_00[0x10];
    s32 flags;
} Settings;

typedef struct Character {
    u8 unknown_0000[0xC64];
    s32 unknown_0C64;
    u8 unknown_0C68[0xBE8];
    f32 speed;
} Character;

typedef struct Events {
    u8 records[8][0x30];
    void *current[8];
    s32 count;
    s32 unknown_1A4;
    s8 states[9];
    u8 unknown_1B1[3];
    f32 rate;
    s32 unknown_1B8;
    f32 last_time;
    s32 unknown_1C0;
    s16 unknown_1C4;
    u8 unknown_1C6[0x7E];
    s32 unknown_244;
    u8 unknown_248[0xC];
} Events;

typedef struct Animation {
    u8 unknown_000[0x2D0];
    Events events;
    Settings *settings;
    u8 unknown_528[0x10];
    Model *model;
    u8 unknown_53C[0x2C];
    Character *character;
    u8 unknown_56C[0x98];
    s32 key;
    f32 time;
    s32 length;
    f32 remaining;
    s32 has_ended;
    s32 loops;
    u8 unknown_61C[8];
    s32 second_key;
    f32 second_time;
    s32 third_key;
    f32 third_time;
    u8 unknown_634[8];
    f32 previous_time;
    u8 unknown_640[0xC];
    f32 rate;
    f32 extra_rate;
    u8 unknown_654[0x12];
    s16 mode;
    u8 unknown_668[4];
    s8 is_paused;
} Animation;

typedef struct Render {
    u8 unknown_0000[0x8930];
    f32 speed;
    u8 unknown_8934[0x1C5];
    s8 has_fixed_speed;
} Render;

extern Render *g_render_data_base;
extern void update_character_animation_event_records(Events *, Settings *, f32);

static inline s32 get_length(Model *model, s32 key)
{
    s32 full = key | 0x80000;
    s32 slot = (full >> 16) - 1;
    s32 index = full & 0xFFFF;

    return model->archives[slot]->motions[index].length;
}

static inline void reset_events(Events *events, Settings *settings)
{
    events->unknown_1C4 = 0;
    events->last_time = -1.0f;
    events->rate = 1.0f;
    events->unknown_1B8 = 0;
    events->states[6] = 0;
    events->states[7] = 0;
    events->states[8] = 0;
    events->states[0] = 0;
    events->count = 0;
    events->current[0] = events->records[0];
    events->current[1] = events->records[1];
    events->current[2] = events->records[2];
    events->current[3] = events->records[3];
    events->current[4] = events->records[4];
    events->current[5] = events->records[5];
    events->current[6] = events->records[6];
    events->current[7] = events->records[7];
    events->states[1] = 0;
    events->states[2] = 0;
    events->states[3] = 0;
    events->states[4] = 0;
    events->states[5] = 0;
    events->unknown_244 = 0;
    update_character_animation_event_records(events, settings, 0.0f);
    events->last_time = -1.0f;
}

/* Moves a character's animation on by one frame. An ended motion stays on its last frame or starts again. */
void func_001E8630(Animation *animation, s32 can_hold)
{
    Character *character;
    Model *model;
    Events *events;
    f32 rate;
    f32 speed;
    f32 step;
    Render *render = g_render_data_base;
    s32 length;

    if (animation->is_paused != 0)
        return;
    character = animation->character;
    model = animation->model;
    events = &animation->events;
    character->unknown_0C64 = 0;
    rate = render->speed * animation->rate;
    speed = animation->events.rate * character->speed;
    if (render->has_fixed_speed)
        speed = 1.0f;
    if (animation->settings->flags & 0x20)
        speed *= 1.0f + animation->extra_rate;
    step = speed * rate;
    animation->time += step;
    length = animation->length;
    if (animation->time >= length) {
        if (can_hold && animation->mode == 2) {
            animation->remaining = 0.0f;
            animation->time = length - 1;
        } else {
            animation->has_ended = 1;
            animation->loops++;
            animation->time = 0.0f;
            animation->remaining = animation->length;
            reset_events(events, animation->settings);
        }
    } else {
        animation->remaining = length - animation->time;
    }
    if (animation->second_key >= 0) {
        length = get_length(model, animation->second_key);
        animation->second_time += step;
        if (animation->second_time >= length) {
            if (can_hold && animation->mode == 2)
                animation->second_time = length - 1;
            else
                animation->second_time = 0.0f;
        }
    }
    if (animation->third_key >= 0) {
        length = get_length(model, animation->third_key);
        animation->third_time += step;
        if (animation->third_time >= length) {
            if (can_hold && animation->mode == 2)
                animation->third_time = length - 1;
            else
                animation->third_time = 0.0f;
        }
    }
    animation->previous_time = animation->time;
}
