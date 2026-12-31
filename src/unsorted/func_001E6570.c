#include "m2c_prelude.h"
#include "vector4.h"
#include "vu_inline.h"

typedef struct Character Character;

struct Character {
    u8 unknown_0000[0xC58];
    f32 depth;
    u8 unknown_0C5C[0x48];
    f32 speed;
    u8 unknown_0CA8[0x15];
    s8 is_waiting;
    u8 unknown_0CBE[0x696];
    Character *opponent;
    u8 unknown_1358[8];
    u8 response[0x504];
    f32 wanted_depth;
    u8 unknown_1868[0x79D];
    s8 is_marked;
    s8 is_closing;
    u8 unknown_2007[6];
    s8 event;
};

typedef struct Task {
    u8 unknown_000[0x568];
    Character *character;
} Task;

typedef struct Render {
    u8 unknown_0000[0x8984];
    s16 is_halted;
    u8 unknown_8986[0x173];
    s8 is_pair_event;
} Render;

typedef struct Shake {
    Vector4 direction;
    f32 unknown_10;
    f32 unknown_14;
    f32 unknown_18[2];
} Shake;

extern Render *g_render_data_base;
extern void add_character_status_property_value(Character *, s32, s32);
extern s32 apply_character_animation_distance_delta(Character *, s32, f32);
extern void begin_character_animation_event_context_if_idle(Character *, s32);
extern void begin_character_animation_transition_status(Character *);
extern void func_001AA3A0(s32, Shake *);
extern void func_001AD8A0(void *);
extern void func_001B25E0(s32, f32, f32);
extern void func_001D9890(Character *, u8, u8, f32);
extern void func_001DB280(Character *, s32, s32, s32, void *, void *);
extern void func_001DE890(Character *);
extern void func_001E1E60(Character *, s32);
extern void func_001E2A30(Character *);
extern void func_001E3330(Character *);
extern s32 get_character_state_flag_2012(Character *);
extern void request_character_animation_event_action(Character *);
extern void reset_character_meta_control_state(Character *);
extern void round_character_state_value_and_set_flag_2012(Character *);
extern void set_character_pair_motion_scale_to_one(Character *);
extern void set_character_render_scalar_from_integer_float(Character *);

static inline void request_event(Character *character, s32 event)
{
    character->event = event;
    request_character_animation_event_action(character);
}

static inline void approach(Character *character)
{
    if (!(character->wanted_depth < 0.0f)) {
        character->depth = character->wanted_depth;
        character->speed = 0.1f;
    }
}

/* Carries out one numbered event of a character's motion. */
void func_001E6570(Task *task, s32 event)
{
    Character *character = task->character;
    Render *render = g_render_data_base;

    switch (event) {
    case 0:
        func_001DB280(character, 1, 3, 1, (u8 *)character + 0x730, NULL);
        break;
    case 1:
        func_001DB280(character, 1, 3, 1, (u8 *)character + 0x740, NULL);
        break;
    case 2:
        func_001DB280(character, 1, 3, 1, (u8 *)character + 0x710, NULL);
        break;
    case 3:
        func_001DB280(character, 1, 3, 1, (u8 *)character + 0x720, NULL);
        break;
    case 4:
        func_001DB280(character, 1, 3, 1, (u8 *)character + 0x780, NULL);
        break;
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
    case 25: {
        s32 first;
        u8 level;

        if (event >= 10 && event <= 15) {
            first = 10;
        } else {
            character = character->opponent;
            first = 20;
        }
        event -= first;
        level = event % 3 * 64 + 127;
        func_001D9890(character, level, level >> 1, 3.0f + 7.0f * (event / 3));
        break;
    }
    case 50:
        request_event(character, 10);
        break;
    case 51:
        request_event(character, 11);
        break;
    case 52:
        request_event(character, 6);
        break;
    case 53:
        request_event(character, 7);
        break;
    case 54:
        request_event(character, 3);
        break;
    case 80:
        character->is_waiting = 1;
        break;
    case 81:
        character->is_waiting = 0;
        break;
    case 40:
        func_001E2A30(character);
        break;
    case 42:
        apply_character_animation_distance_delta(character->opponent, 4, 1000.0f);
        add_character_status_property_value(character, 6, 1);
        character->is_closing = 0;
        break;
    case 44:
        func_001E1E60(character, 0);
        break;
    case 100:
        if (render->is_halted == 0) {
            begin_character_animation_event_context_if_idle(character, 0x200800);
            func_001AD8A0(character->response);
        }
        break;
    case 102:
        reset_character_meta_control_state(character);
        break;
    case 101:
        func_001B25E0(0, 0.8f, 0.005f);
        break;
    case 60:
        character->is_marked = 1;
        break;
    case 61:
        character->is_marked = 0;
        break;
    case 62:
    case 63:
    case 64: {
        Shake shake;

        vu_clear(&shake.direction);
        shake.direction.v[1] = 0.5f * (event - 61);
        shake.unknown_14 = 0.5f + 0.15f * (event - 62);
        shake.unknown_10 = 0.6f;
        func_001AA3A0(2, &shake);
        break;
    }
    case 65:
    case 66:
    case 67: {
        Shake shake;

        vu_clear(&shake.direction);
        shake.direction.v[0] = 0.5f * (event - 64);
        shake.unknown_14 = 0.5f + 0.15f * (event - 65);
        shake.unknown_10 = 0.6f;
        func_001AA3A0(2, &shake);
        break;
    }
    case 70:
        set_character_render_scalar_from_integer_float(character);
        break;
    case 71:
        approach(character);
        break;
    case 72:
        if (render->is_pair_event)
            approach(character);
        break;
    case 103:
        break;
    case 104:
    case 105:
        if (render->is_pair_event) {
            round_character_state_value_and_set_flag_2012(character);
            if (get_character_state_flag_2012(character->opponent))
                set_character_pair_motion_scale_to_one(character);
        }
        break;
    case 110:
        func_001DE890(character);
        character->is_closing = 0;
        break;
    case 120:
        begin_character_animation_transition_status(character);
        break;
    case 121:
        func_001E3330(character);
        break;
    }
}
