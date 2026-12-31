#include "m2c_prelude.h"

typedef struct Animation {
    u8 unknown_00;
    s8 delay;
    u8 unknown_02[18];
} Animation;

typedef struct Actor {
    u8 unknown_0000[0x650];
    u8 variant[0x520];
    s32 motion;
    u8 unknown_0B74[0x30];
    s32 character;
    u8 unknown_0BA8[8];
    s16 *status;
    u8 unknown_0BB4[0xE8];
    f32 rate;
    u8 unknown_0CA0[0xC];
    s16 state;
    u8 unknown_0CAE[4];
    u16 state_mask;
    s16 animation;
    u8 unknown_0CB6[7];
    s8 unknown_0CBD;
    u8 unknown_0CBE[0x692];
    s32 side;
    u8 unknown_1354[0x46C];
    f32 damage;
    u8 unknown_17C4[0x50];
    f32 vertical_speed;
    f32 horizontal_speed;
    u8 unknown_181C[6];
    s16 jump_kind;
    u8 unknown_1824[0x1F];
    s8 unknown_1843;
    f32 unknown_1844;
    u8 unknown_1848[0x204];
    s32 is_timed;
    f32 timer;
    u8 unknown_1A54[0x2A4];
    u8 *animations;
    s32 step;
    u8 unknown_1D00[0xB8];
    s32 is_transforming;
    u8 unknown_1DBC[0x23C];
    s8 unknown_1FF8;
    s8 is_flying;
    u8 unknown_1FFA[0xA];
    s8 unknown_2004;
    u8 unknown_2005[0x2B];
} Actor;

typedef struct RenderData {
    u8 unknown_0000[0x830];
    Actor actors[4];
    u8 unknown_88F0[0x28];
    s32 count;
    u8 unknown_891C[0x1C];
    s32 mode;
    u8 unknown_893C[0x1B3];
    s8 unknown_8AEF;
} RenderData;

typedef struct Event {
    s32 side;
    s32 flag;
    s32 time;
    s32 unknown_0C;
} Event;

typedef struct Notice {
    u8 unknown_00[0x20];
    s32 side;
    u8 unknown_24[4];
    s16 character;
    u8 unknown_2A[0x16];
} Notice;

extern RenderData *g_render_data_base;
extern void func_0024B410(Actor *);
extern void func_0022AA80(s32, Event *);
extern void func_002481B0(s32, Notice *);
extern void select_character_animation_variant(void *, s32);
extern s32 count_character_animation_selector_matches(s32, s32);
extern s32 apply_character_health_delta(Actor *, s32, u32);
extern void apply_character_animation_mode_three_adjustment(Actor *);
extern void set_character_animation_state_mode(Actor *, s32);
extern void dispatch_character_state_action(Actor *, s32);

static inline f32 get_delay(Actor *actor)
{
    if (*actor->status != 0 && count_character_animation_selector_matches(0, 27) > 0)
        return 0.0f;
    return ((Animation *)(actor->animations + 0xDC))[actor->character].delay * 1000;
}

static inline void start_transformation(Actor *actor)
{
    Event event;
    Notice notice;

    select_character_animation_variant(actor->variant, 0);
    event.side = actor->side;
    event.flag = 0;
    event.time = get_delay(actor);
    func_0022AA80(8, &event);
    notice.side = actor->side;
    notice.character = actor->character;
    func_002481B0(1, &notice);
}

static inline void finish_transformation(Actor *actor)
{
    Event event;

    actor->is_timed = 0;
    actor->timer = 0.0f;
    if (actor->is_transforming != 0)
        start_transformation(actor);
    func_0024B410(actor);
    event.side = actor->side;
    event.flag = 0;
    func_0022AA80(0x33, &event);
}

static inline void release_actor(Actor *actor)
{
    RenderData *data = g_render_data_base;
    s32 i;

    if (data->mode == 4) {
        for (i = 0; i < data->count; i++) {
            if (data->actors[i].unknown_1FF8 != -1)
                data->actors[i].unknown_1FF8 = 2;
            if (data->actors[i].state == 15 && data->actors[i].animation == 0)
                data->actors[i].state_mask = 0;
        }
    }
    actor->unknown_1843 = -1;
    actor->unknown_1844 = 0.0f;
}

static inline void fall(Actor *actor, RenderData *data, Actor *other)
{
    s32 i;

    actor->animation = 1;
    actor->is_flying = 1;
    actor->motion = 0x100;
    dispatch_character_state_action(actor, 15);
    data->unknown_8AEF = 0;
    actor->unknown_0CBD = 1;
    actor->unknown_2004 = 0;
    for (i = 0; i < data->count; i++, other++) {
        if (other->unknown_1FF8 != -1)
            other->unknown_1FF8 = 0;
    }
}

static inline void jump(Actor *actor)
{
    actor->animation = 0;
    actor->jump_kind = 0;
    actor->horizontal_speed = 0.0f;
    actor->vertical_speed = 0.0f;
    dispatch_character_state_action(actor, 16);
    actor->unknown_1FF8 = 2;
    actor->unknown_2004 = 1;
    actor->unknown_0CBD = 0;
}

void func_001E3010(Actor *actor)
{
    RenderData *data = g_render_data_base;
    Actor *actors = data->actors;

    if (actor->step != 42)
        return;
    if (actor->step == 42)
        finish_transformation(actor);
    apply_character_health_delta(actor, (s32)actor->damage, 0xC00);
    release_actor(actor);
    apply_character_animation_mode_three_adjustment(actor);
    set_character_animation_state_mode(actor, 0);
    actor->rate = 1.0f;
    if (data->mode != 4 || actor->unknown_1FF8 == -1)
        fall(actor, data, actors);
    else if (actor->unknown_1FF8 == 2)
        jump(actor);
}
