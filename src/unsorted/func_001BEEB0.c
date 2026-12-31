#include "m2c_prelude.h"

typedef struct Motion {
    u8 unknown_00[0xC];
    f32 height;
} Motion;

typedef struct Fighter {
    u8 unknown_0000[0x44];
    f32 height;
    u8 unknown_0048[0xB6C];
    Motion *motion;
    u8 unknown_0BB8[0xA8];
    f32 frame;
    s32 finished;
    u8 unknown_0C68[0x34];
    f32 speed;
    u8 unknown_0CA0[0x12];
    u16 flags;
    s16 stance;
    s16 unknown_0CB6;
    f32 held;
    u8 unknown_0CBC[0x6A4];
    u8 combo[0x44];
    s16 unknown_13A4;
    u8 unknown_13A6[0x12];
    s32 combo_step;
    u8 unknown_13BC[0x48C];
    f32 ground;
    u8 unknown_184C[0x1C];
    s32 transform_flags;
    u8 unknown_186C[0x78D];
    s8 airborne;
    u8 unknown_1FFA;
    s8 unknown_1FFB;
    u8 unknown_1FFC;
    s8 unknown_1FFD;
    u8 unknown_1FFE[6];
    s8 unknown_2004;
    u8 unknown_2005;
    s8 unknown_2006;
    u8 unknown_2007[9];
    s8 unknown_2010;
    s8 unknown_2011;
} Fighter;

extern u8 *g_render_data_base;

typedef struct Combo {
    u8 unknown_00[0x58];
    s32 step;
    u8 unknown_5C[8];

    struct {
        s16 action;
        s16 unknown_02;
    } steps[1];
} Combo;

extern void (*const D_0041FAD0[])(Fighter *);
extern void func_001AD910(void *);
extern void advance_character_frame_state_with_unit_scale(Fighter *, s32);
extern s32 select_character_render_action_callback(Fighter *);
extern s32 select_character_render_callback_from_animation_state(Fighter *);
extern void release_character_animation_pending_request(Fighter *);
extern void set_character_animation_transform(Fighter *);
extern void record_character_animation_status_event(s32, Fighter *);

static inline s8 is_airborne(Fighter *fighter)
{
    return fighter->airborne;
}

static inline void set_flags(Fighter *fighter, s32 flags)
{
    fighter->flags = flags;
    if (fighter->unknown_2010 != 0)
        fighter->flags |= 0x8000;
    if (fighter->unknown_2011 != 0)
        fighter->flags |= 0x4000;
}

static inline void restart(Fighter *fighter)
{
    set_flags(fighter, 0x10);
    fighter->unknown_1FFD = 1;
    release_character_animation_pending_request(fighter);
}

static inline void start(Fighter *fighter, s32 action)
{
    fighter->unknown_2004 = 1;
    fighter->unknown_1FFB = 1;
    if (action != 15)
        fighter->unknown_0CB6 = 0;
}

static inline void land(Fighter *fighter, f32 height)
{
    if (fighter->height - height - fighter->ground <= 0.0f) {
        fighter->transform_flags |= 8;
        fighter->airborne = 0;
    }
}

/* Ends or continues the combo of a fighter and starts its next action. */
void func_001BEEB0(Fighter *fighter)
{
    s32 action = -1;
    Combo *combo;
    s8 airborne;
    f32 step = *(f32 *)(g_render_data_base + 0x8930) * fighter->speed;
    if (!(fighter->flags & 0x80) && fighter->frame <= 10.0f)
        set_flags(fighter, 1);
    else
        func_001AD910(fighter->combo);
    advance_character_frame_state_with_unit_scale(fighter, 0);
    if (fighter->flags & 0x80) {
        if (fighter->unknown_13A4 > -1) {
            action = select_character_render_action_callback(fighter);
            combo = (Combo *)fighter->combo;
            if (combo->steps[combo->step].action >= 0 || !(fighter->held < 15.0f * step))
                restart(fighter);
        } else {
            action = select_character_render_callback_from_animation_state(fighter);
            if (action != 3 || !(fighter->held < 15.0f * step))
                restart(fighter);
        }
    }
    if (fighter->finished != 0 || action == 11) {
        if (action < 0) {
            if (fighter->unknown_13A4 > -1)
                action = select_character_render_action_callback(fighter);
            else
                action = select_character_render_callback_from_animation_state(fighter);
            if (action == 11)
                action = 3;
        }
        fighter->transform_flags = 1;
        airborne = is_airborne(fighter);
        if (airborne != 0)
            land(fighter, fighter->motion->height);
        set_character_animation_transform(fighter);
        if (action == 0)
            fighter->stance = 1;
        else
            fighter->stance = 0;
        start(fighter, action);
        fighter->unknown_2006 = 0;
        D_0041FAD0[action](fighter);
        record_character_animation_status_event(1, fighter);
    }
}
