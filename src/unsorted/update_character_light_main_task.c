#include "m2c_prelude.h"

typedef struct Light {
    s32 unknown_00, kind;
    u8 unknown_08[0x14];
    f32 level;
} Light;

typedef struct Slot {
    Light *light;
    s32 unknown_04;
} Slot;

typedef struct Actor {
    u8 unknown_0000[0xC9C];
    f32 rate;
    u8 unknown_0CA0[0xB34];
    f32 light_level, light_limit;
    u8 unknown_17DC[0x264];
    f32 light_time;
    u8 unknown_1A44[0x5EC];
} Actor;

typedef struct RenderData {
    u8 unknown_0000[0x268];
    Slot lights[0xB9];
    Actor actors[4];
    u8 unknown_88F0[0x28];
    s32 actor_count;
    u8 unknown_891C[0x10];
    s32 is_halted;
    f32 speed;
    u8 unknown_8934[0x28];
    f32 frozen_time;
    u8 unknown_8960[0x24];
    s16 event;
    u8 unknown_8986[0x16C];
    s8 is_frozen, frozen_side;
} RenderData;

extern RenderData *g_render_data_base;
extern void dispatch_character_light_update(Light *);
extern void set_render_scalar_value(f32);

static inline s32 is_frozen(void)
{
    return g_render_data_base->is_frozen && g_render_data_base->frozen_time > 0.0f ? 1 : 0;
}

static inline s32 get_frozen_side(void)
{
    return is_frozen() ? g_render_data_base->frozen_side : -1;
}

static inline f32 get_ratio(Actor *actor)
{
    return (actor->light_time > 0.0f ? actor->light_limit : actor->light_level) / actor->light_limit;
}

void update_character_light_main_task(void)
{
    RenderData *render = g_render_data_base;
    Slot *slots = render->lights;
    s32 i;
    s32 j;

    dispatch_character_light_update(slots[0].light);
    if (render->actor_count <= 2) {
        for (i = 0; i < render->actor_count; i++) {
            for (j = 0; j < 2; j++) {
                s32 first = j == 0 ? 1 : 3;
                s32 number = first + i;
                f32 speed;

                if (slots[number].light->kind != 4) {
                    speed = render->speed;
                } else {
                    slots[number].light->level = get_ratio(&render->actors[i]);
                    if (g_render_data_base->is_halted ||
                        (i == get_frozen_side() && g_render_data_base->event == 0))
                        speed = 0.0f;
                    else
                        speed = render->speed;
                }
                set_render_scalar_value(speed);
                dispatch_character_light_update(slots[number].light);
            }
        }
    } else {
        /* The original never compares i with the number of actors here. */
        for (i = 0; render->actor_count; i++) {
            set_render_scalar_value(render->actors[i].rate);
            dispatch_character_light_update(slots[i + 1].light);
        }
    }
}
