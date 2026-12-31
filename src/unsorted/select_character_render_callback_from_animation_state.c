#include "m2c_prelude.h"

typedef struct Character {
    u8 unknown_0000[0x650];
    f32 last_position[4];
    u8 unknown_0660[0x20];
    f32 position[4];
    u8 unknown_0690[0x61C];
    s16 state;
    u8 unknown_0CAE[0x6A6];
    struct Character *opponent;
    u8 unknown_1358[0x44C];
    s32 facing;
    u8 unknown_17A8[4];
    s32 phase;
    u8 unknown_17B0[0x24];
    f32 low_limit;
    f32 high_limit;
    u8 unknown_17DC[0x30];
    f32 unknown_180C;
    u8 unknown_1810[0x230];
    f32 unknown_1A40;
    u8 unknown_1A44[0x5A8];
    s16 unknown_1FEC;
    u8 unknown_1FEE[0xA];
    s8 unknown_1FF8;
    u8 unknown_1FF9[0x16];
    s8 unknown_200F;
    s8 unknown_2010;
    u8 unknown_2011[2];
    s8 unknown_2013;
} Character;

typedef struct Render {
    u8 unknown_0000[0x7E2];
    s16 mode;
    u8 unknown_07E4[0x81D3];
    s8 step;
    u8 unknown_89B8[0x130];
    s32 flags;
} Render;

extern Render *g_render_data_base;
extern s32 passes_character_render_state_gate(Character *);
extern s32 select_hyper_render_callback(Character *);
extern s32 choose_character_render_callback_fallback(Character *);
extern s32 is_phase_in_window_centered_at_180(s32, f32);
extern f32 squared_length_xyz(const f32 *);

static inline s32 get_flag(s32 flag)
{
    if (g_render_data_base)
        return g_render_data_base->flags & flag;
    return 0;
}

static inline void subtract(f32 *result, const f32 *a, const f32 *b)
{
    asm {
        lqc2 vf1, 0(a)
        lqc2 vf2, 0(b)
        vsub.xyz vf1, vf1, vf2
        sqc2 vf1, 0(result)
    }
}

static inline s32 get_step_result(Character *character, s32 passes)
{
    s32 allowed = 0;

    switch (g_render_data_base->step) {
    case 0:
        break;
    case 1:
        allowed = (s32)(passes ? (void *)1 : 0);
        break;
    case 2:
        if (character->unknown_180C > 0.0f && passes)
            allowed = 1;
        break;
    }
    return allowed;
}

/* Chooses the next action of a computer fighter, from the mode, the distance and the direction it faces. */
s32 select_character_render_callback_from_animation_state(Character *character)
{
    Render *render;
    f32 offset[4];
    s32 passes;
    f32 distance;
    s32 result;

    if (character->unknown_1FF8 <= 0)
        return 0;
    render = g_render_data_base;
    result = -1;
    passes = passes_character_render_state_gate(character);
    if (character->unknown_2013 == 1)
        return 0x29;
    if (character->unknown_200F == 1)
        return 0x33;
    switch (render->mode) {
    case 3:
        if (g_render_data_base->step != 3)
            return get_step_result(character, passes);
        break;
    case 4: {
        s32 hyper = select_hyper_render_callback(character);

        if (hyper != -3)
            result = hyper;
        break;
    }
    }
    if (result < 0)
        result = choose_character_render_callback_fallback(character);
    if (result == 1) {
        if (passes == 0)
            result = 0;
        else if (is_phase_in_window_centered_at_180(character->phase, 200.0f))
            result = 3;
    }
    if (result == 4) {
        if (character->unknown_1FF8 == 1)
            result = 0;
        if (!((character->unknown_1A40 > 0.0f ? character->high_limit : character->low_limit) <
              character->high_limit))
            result = 0;
        if (character->unknown_2010)
            result = 0;
    }
    if (result == 0x30 || result == 0x31) {
        if (get_flag(0x800) || character->unknown_1FEC == 0)
            result = 0x31;
        if (result == 0x31 && get_flag(0x400))
            result = 0;
        if (character->unknown_1FF8 == 1)
            result = 0;
    }
    if (is_phase_in_window_centered_at_180(character->phase, 120.0f)) {
        switch (result) {
        case 7:
            result = 8;
            break;
        case 8:
            result = 7;
            break;
        }
    }
    if (is_phase_in_window_centered_at_180(character->phase, 145.0f) && result != 0 && result != 7 &&
        result != 8)
        result = 13;
    subtract(offset, character->position, character->opponent->last_position);
    offset[1] = 0.0f;
    distance = squared_length_xyz(offset);
    if (result == 9) {
        if ((character->state != 5 && character->state != 9) ||
            (character->opponent->state != 6 && character->opponent->state != 11 && distance < 225.0f))
            result = 5;
    }
    if (result == 11) {
        if (character->state != 11) {
            if (character->state != 6 || !(distance < 19600.0f))
                result = 6;
        } else {
            if (distance > 22500.0f)
                result = 6;
        }
    }
    return result;
}
