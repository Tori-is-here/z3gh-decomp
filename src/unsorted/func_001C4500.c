#include "m2c_prelude.h"
typedef struct Actor {
    u8 unknown_0000[0x1350];
    s32 side;
    u8 unknown_1354[0x50];
    s16 unknown_13A4;
    u8 unknown_13A6[0x68C];
    s16 result;
    u8 unknown_1A34[2];
    s16 hits;
    s16 power;
} Actor;
typedef struct Render {
    u8 unknown_0000[0x8918];
    s32 actor_count;
    u8 unknown_891C[0x14];
    f32 speed;
    u8 unknown_8934[0x40];
    Actor *actors[2];
} Render;
extern Render *g_render_data_base;
extern s32 count_matching_character_mask_entries(s16);
extern s32 should_apply_character_animation_random_adjustment(Actor *);
extern f32 get_character_animation_scale_by_key(s32);
extern s32 set_character_animation_scale_by_key(s32, f32);
extern void add_character_status_property_value(Actor *, s32, s32);
extern s32 get_character_status_property_value(Actor *, s32);
extern void raise_character_status_property_if_greater(Actor *, s32, s32);
extern u32 advance_pseudorandom_state(s32);
static inline s32 compare(s32 difference, s32 limit)
{
    if (difference > limit)
        return 1;
    if (difference < -limit)
        return -1;
    return 0;
}
s32 func_001C4500(void)
{
    Render *render = g_render_data_base;
    s32 amount;
    s32 i;
    Actor *actor;
    s32 result;
    s32 total;
    f32 scale;

    for (i = 0; i < render->actor_count; i++) {
        actor = render->actors[i];
        if (actor->unknown_13A4 > -1)
            amount = count_matching_character_mask_entries(actor->unknown_13A4);
        else
            amount = should_apply_character_animation_random_adjustment(actor);
        actor->hits += (s16)amount;
        scale = get_character_animation_scale_by_key(actor->side);
        if (amount > 0)
            scale += 0.05f * render->speed * amount;
        else
            scale -= 0.01f * render->speed;
        set_character_animation_scale_by_key(actor->side, scale > 2.0f ? 2.0f : scale < 1.0f ? 1.0f : scale);
        add_character_status_property_value(actor, 14, amount);
        raise_character_status_property_if_greater(actor, 15, get_character_status_property_value(actor, 14));
    }
    total = compare(render->actors[0]->power - render->actors[1]->power, 40);
    result = compare(render->actors[0]->hits - render->actors[1]->hits, 8);
    result += total;
    if (result > 0) {
        render->actors[0]->result = 0;
        render->actors[1]->result = -result;
        return 0;
    }
    if (result < 0) {
        render->actors[0]->result = result;
        render->actors[1]->result = 0;
        return 1;
    }
    if (advance_pseudorandom_state(0x20) & 1) {
        render->actors[0]->result = 0;
        render->actors[1]->result = -1;
    } else {
        render->actors[0]->result = -1;
        render->actors[1]->result = 0;
    }
    return 0;
}
