#include "m2c_prelude.h"
#include "vu_inline.h"

#define MAX(a, b) ((a) >= (b) ? (a) : (b))

typedef struct Vector {
    f32 x, y, z, w;
} Vector;

typedef struct Setup {
    Vector position;
    u8 unknown_10[4];
    s16 animation;
    s16 next_animation;
    u8 unknown_18[6];
    s16 level;
    s16 flags;
    u8 unknown_22[2];
    s32 health;
    s32 max_health;
    s32 guard;
    s32 max_guard;
} Setup;

typedef struct Rule {
    s8 unknown_00;
    s8 guard;
    u8 unknown_02[0x12];
} Rule;

typedef struct RuleTable {
    u8 unknown_00[0xDC];
    Rule rules[1];
} RuleTable;

typedef struct RenderData {
    u8 unknown_000[0x690];
    Vector center;
    u8 unknown_6A0[0x142];
    s16 mode;
} RenderData;

typedef struct Character {
    u8 unknown_0000[0x40];
    Vector position;
    u8 unknown_0050[0x600];
    u8 first_motion[0x10];
    u8 unknown_0660[0x528];
    void *object;
    u8 unknown_0B8C[0x18];
    s32 rule;
    u8 unknown_0BA8[0x8];
    s16 *condition;
    u8 unknown_0BB4[0xF0];
    f32 unknown_0CA4;
    f32 unknown_0CA8;
    u8 unknown_0CAC[0x2];
    s16 state;
    s16 unknown_0CB0;
    u8 unknown_0CB2[0x4];
    s16 unknown_0CB6;
    u8 unknown_0CB8[0x18];
    u8 second_motion[0x10];
    u8 unknown_0CE0[0x670];
    s32 side;
    u8 unknown_1354[0xC];
    u8 unknown_1360[0x40];
    u8 unknown_13A0[0x1A4];
    s32 unknown_1544;
    u8 unknown_1548[0x258];
    s32 unknown_17A0;
    s32 unknown_17A4;
    s32 unknown_17A8;
    s32 unknown_17AC;
    u8 unknown_17B0[0xC];
    s32 unknown_17BC;
    f32 health;
    f32 bonus;
    u8 unknown_17C8[0x4];
    f32 shown_health;
    f32 max_health;
    f32 guard;
    f32 max_guard;
    u8 unknown_17DC[0x8];
    s32 unknown_17E4;
    f32 unknown_17E8;
    f32 unknown_17EC;
    f32 unknown_17F0;
    s32 unknown_17F4;
    s32 unknown_17F8;
    s16 unknown_17FC;
    s16 unknown_17FE;
    u8 unknown_1800[0x8];
    s32 unknown_1808;
    s32 unknown_180C;
    u8 unknown_1810[0x33];
    s8 unknown_1843;
    s32 unknown_1844;
    u8 unknown_1848[0x4];
    f32 unknown_184C;
    f32 unknown_1850;
    s32 unknown_1854;
    s32 unknown_1858;
    s32 unknown_185C;
    s32 unknown_1860;
    u8 unknown_1864[0x4];
    s32 unknown_1868;
    s16 unknown_186C;
    u8 unknown_186E[0x26];
    f32 unknown_1894;
    s32 unknown_1898;
    s32 unknown_189C;
    s32 unknown_18A0;
    f32 unknown_18A4;
    s32 unknown_18A8;
    u8 unknown_18AC[0x14];
    f32 unknown_18C0;
    u8 unknown_18C4[0x4];
    s32 unknown_18C8;
    s32 unknown_18CC;
    s32 unknown_18D0;
    s32 unknown_18D4;
    s32 unknown_18D8;
    u8 unknown_18DC[0x10C];
    s16 unknown_19E8;
    s16 unknown_19EA;
    s16 unknown_19EC;
    s16 unknown_19EE;
    s16 unknown_19F0;
    u8 unknown_19F2[0x2];
    s32 unknown_19F4;
    s32 unknown_19F8;
    s32 unknown_19FC;
    s32 unknown_1A00;
    s32 unknown_1A04;
    s32 unknown_1A08;
    u8 unknown_1A0C[0x18];
    s32 unknown_1A24;
    s32 unknown_1A28;
    s32 unknown_1A2C;
    u8 unknown_1A30[0x10];
    f32 unknown_1A40;
    f32 unknown_1A44;
    s32 unknown_1A48;
    s32 unknown_1A4C;
    f32 unknown_1A50;
    f32 unknown_1A54;
    s16 unknown_1A58;
    s16 unknown_1A5A;
    s16 unknown_1A5C;
    s8 unknown_1A5E;
    u8 unknown_1A5F[0x5];
    s8 unknown_1A64;
    u8 unknown_1A65[0x7];
    s32 unknown_1A6C;
    u8 unknown_1A70[0x44];
    s32 unknown_1AB4;
    s16 unknown_1AB8;
    u8 unknown_1ABA[0x6];
    s32 unknown_1AC0;
    s32 unknown_1AC4;
    s32 unknown_1AC8;
    s16 unknown_1ACC;
    s16 unknown_1ACE;
    s16 unknown_1AD0;
    u8 unknown_1AD2[0xE];
    s32 unknown_1AE0;
    u8 unknown_1AE4[0x20C];
    s32 unknown_1CF0;
    Setup *setup;
    RuleTable *rules;
    u8 unknown_1CFC[0xB8];
    s16 unknown_1DB4;
    u8 unknown_1DB6[0x12E];
    s32 unknown_1EE4;
    u8 unknown_1EE8[0xFC];
    s8 unknown_1FE4;
    u8 unknown_1FE5[0x1];
    s16 unknown_1FE6;
    s16 unknown_1FE8;
    s16 unknown_1FEA;
    s16 unknown_1FEC;
    s16 unknown_1FEE;
    s16 unknown_1FF0;
    u8 unknown_1FF2[0x2];
    f32 unknown_1FF4;
    u8 unknown_1FF8[0x1];
    s8 unknown_1FF9;
    s8 unknown_1FFA;
    s8 unknown_1FFB;
    s8 unknown_1FFC;
    u8 unknown_1FFD[0x1];
    s8 unknown_1FFE;
    s8 unknown_1FFF;
    u8 unknown_2000[0x1];
    s8 unknown_2001;
    s8 unknown_2002;
    s8 unknown_2003;
    s8 unknown_2004;
    s8 unknown_2005;
    s8 unknown_2006;
    s8 unknown_2007;
    s8 unknown_2008;
    s8 unknown_2009;
    u8 unknown_200A[0x1];
    s8 unknown_200B;
    s8 unknown_200C;
    s8 unknown_200D;
    s8 unknown_200E;
    s8 unknown_200F;
    s8 unknown_2010;
    s8 unknown_2011;
    u8 unknown_2012[0x1];
    s8 unknown_2013;
    s8 unknown_2014;
    u8 unknown_2015[0x1];
    s8 unknown_2016;
    s8 unknown_2017;
    s8 unknown_2018;
    s8 unknown_2019;
    s8 unknown_201A;
    s8 unknown_201B;
    s8 unknown_201C;
    s8 unknown_201D;
    s8 unknown_201E;
    s8 unknown_201F;
    s8 unknown_2020;
} Character;

extern RenderData *g_render_data_base;
extern void (*D_0041FAD0[])(Character *);
extern f32 squared_length_xyz(void *);
extern void initialize_identity_matrix(void *);
extern void func_001E6420(void *);
extern s32 lookup_character_animation_transition_rule(Character *, s32);
extern void func_001E2500(Character *, s32, s32);
extern void process_character_animation_slot_events_twin(Character *, s32);
extern void process_character_animation_slot_events(Character *, s32);
extern void select_character_animation_variant_for_meta_index(Character *, s32);
extern void refresh_character_animation_binding_if_ready(Character *);
extern void record_character_animation_status_event(s32, Character *);
extern void func_001DD8E0(Character *);
extern void func_001DD7C0(Character *);
extern void update_character_animation_pair_state(Character *);
extern void install_character_transform_resource_context(void *);
extern void copy_motion_primary_to_alternate(void *);
extern void func_001AD960(void *);
extern s32 count_character_animation_selector_matches(s32, s32);
extern void set_character_render_scalar_disabled(Character *);
extern void initialize_character_animation_record_pair(Character *);
extern void initialize_character_status_property_record(Character *);
extern void func_001DFBD0(Character *);
extern void reset_character_animation_record_resources(Character *, s32);
extern void reset_character_animation_action_record(Character *);
extern void release_character_animation_rpc_state_if_active(Character *);
extern void set_character_animation_rpc_state_to_empty(Character *);
extern void reset_character_animation_state_queue(Character *);
extern void reset_character_animation_word_queue(Character *);
extern void reset_character_animation_event_state(Character *, s32);
extern void stop_character_timed_flag_state(Character *);
extern void evaluate_character_animation_condition(Character *, s32);

static inline f32 get_rule_guard(Character *character)
{
    if (*character->condition != 0 && count_character_animation_selector_matches(0, 0x1B) > 0)
        return 0.0f;
    return character->rules->rules[character->rule].guard * 1000;
}

static inline f32 get_guard(Character *character)
{
    s32 guard = character->setup->guard;

    if (guard != -1)
        return guard;
    return get_rule_guard(character);
}

/* Prepares a character for a round from its setup record. */
void func_001C88C0(Character *character)
{
    RenderData *render = g_render_data_base;
    s32 number;
    s32 value;

    vu_copy(&character->position, &render->center);
    if (squared_length_xyz(character->setup) == 0.0f) {
        character->setup->position.x = character->side == 0 ? -15.0f : 15.0f;
        character->setup->position.y = 0.0f;
        character->setup->position.z = 0.0f;
        character->setup->position.w = 1.0f;
    }
    vu_add(&character->position, &character->position, character->setup);
    character->unknown_1FF9 = (character->setup->flags & 1) != 0;
    initialize_identity_matrix(character);
    func_001E6420(character->first_motion);
    func_001E6420(character->second_motion);
    character->unknown_1FE4 = 0;
    character->unknown_1A48 = -1;
    character->unknown_1A44 = 1.0f;
    character->unknown_1A40 = -1.0f;
    number = character->setup->animation;
    switch (lookup_character_animation_transition_rule(character, number)) {
    case 1:
        func_001E2500(character, character->setup->next_animation, number);
        break;
    case 2:
        process_character_animation_slot_events_twin(character, number);
        break;
    case 3:
        process_character_animation_slot_events(character, number);
        break;
    case 4:
        character->unknown_1FE4 = 1;
    default:
        select_character_animation_variant_for_meta_index(character, character->setup->animation);
        break;
    }
    refresh_character_animation_binding_if_ready(character);
    character->state = -1;
    character->unknown_0CB0 = 0;
    character->unknown_2004 = 1;
    character->unknown_1FFB = 1;
    character->unknown_0CB6 = 0;
    character->unknown_2006 = 0;
    D_0041FAD0[0](character);
    record_character_animation_status_event(1, character);
    func_001DD8E0(character);
    func_001DD7C0(character);
    character->unknown_0CA4 = 1.0f;
    character->unknown_0CA8 = 0.0f;
    update_character_animation_pair_state(character);
    install_character_transform_resource_context(character->object);
    copy_motion_primary_to_alternate(character->object);
    character->unknown_17A0 = 0;
    character->unknown_1544 = character->unknown_1EE4;
    func_001AD960(character->unknown_1360);
    character->shown_health = character->health =
        character->setup->health > 0 ? character->setup->health : 3000;
    value = character->setup->level - character->unknown_1898 - 1;
    value = value > 0 ? value : 0;
    character->max_health = character->health + value * character->bonus;
    character->bonus = MAX(character->setup->max_health, character->health);
    character->guard = get_guard(character);
    character->max_guard = MAX(character->setup->max_guard, character->guard);
    character->unknown_17E8 = 0.0f;
    character->unknown_17EC = 1000.0f;
    character->unknown_17F0 = 0.0f;
    character->unknown_200B = (character->setup->flags & 4) != 0;
    character->unknown_2009 = 0;
    switch (render->mode) {
    case 3:
        character->unknown_200B = 1;
        character->unknown_2009 = 1;
        break;
    case 4:
        character->unknown_200B = 1;
        break;
    case 6:
        character->unknown_200B = 1;
        character->unknown_2009 = 1;
        break;
    }
    character->unknown_1843 = -1;
    character->unknown_17E4 = 0;
    character->unknown_184C = -1.0f;
    character->unknown_1868 = 0;
    character->unknown_1850 = 1.0f;
    character->unknown_17BC = 0;
    character->unknown_17A4 = 0;
    character->unknown_17A8 = 0;
    character->unknown_17AC = 0;
    character->unknown_17F4 = 0;
    character->unknown_17F8 = 0;
    character->unknown_17FC = 0;
    character->unknown_17FE = 0;
    character->unknown_1808 = 0;
    character->unknown_180C = 0;
    character->unknown_1844 = 0;
    character->unknown_1A6C = 0;
    character->unknown_1854 = 0;
    character->unknown_1858 = 0;
    character->unknown_185C = 0;
    set_character_render_scalar_disabled(character);
    character->unknown_1868 = 0;
    character->unknown_186C = 0;
    initialize_character_animation_record_pair(character);
    character->unknown_1894 = 0.0f;
    character->unknown_189C = -1;
    character->unknown_1898 = 0;
    character->unknown_18A4 = 1.0f;
    character->unknown_18A0 = 0;
    character->unknown_18A8 = 0;
    character->unknown_18C0 = character->unknown_1FFF ? 1.0f : 0.0f;
    character->unknown_18C8 = 0;
    character->unknown_18CC = 0;
    character->unknown_18D0 = 0;
    character->unknown_18D4 = 0;
    character->unknown_18D8 = 1;
    character->unknown_1A50 = -1.0f;
    character->unknown_1A54 = -1.0f;
    character->unknown_1A5E = -1;
    character->unknown_1AB8 = -1;
    character->unknown_1CF0 = -1;
    character->unknown_19E8 = 0;
    character->unknown_19EA = 0;
    character->unknown_19EC = 0;
    character->unknown_19EE = 0;
    character->unknown_19F0 = 0;
    character->unknown_19F4 = 0;
    character->unknown_19F8 = 0;
    character->unknown_19FC = 0;
    character->unknown_1A00 = 0;
    character->unknown_1A04 = 0;
    character->unknown_1A08 = 0;
    character->unknown_1A24 = 0;
    character->unknown_1A28 = 0;
    character->unknown_1A2C = 0;
    character->unknown_1A4C = 0;
    character->unknown_1860 = 0;
    character->unknown_1A58 = 0;
    character->unknown_1A5A = 0;
    character->unknown_1A5C = 0;
    character->unknown_1A64 = 0;
    character->unknown_1AB4 = 0;
    character->unknown_1AC0 = 0;
    character->unknown_1AC4 = 0;
    character->unknown_1AC8 = 0;
    character->unknown_1ACC = 0;
    character->unknown_1ACE = 0;
    character->unknown_1AD0 = 0;
    character->unknown_1AE0 = 0;
    character->unknown_1DB4 = 0;
    initialize_character_status_property_record(character);
    character->unknown_1FF4 = -1.0f;
    character->unknown_1FFA = 0;
    character->unknown_201D = 1;
    character->unknown_1FFC = 0;
    character->unknown_1FFE = 0;
    character->unknown_2001 = 0;
    character->unknown_2002 = 0;
    character->unknown_2003 = 0;
    character->unknown_2005 = 0;
    character->unknown_2006 = 0;
    character->unknown_2007 = 0;
    character->unknown_2008 = 0;
    character->unknown_200C = 0;
    character->unknown_200D = 0;
    character->unknown_200E = 0;
    character->unknown_200F = 0;
    character->unknown_2010 = 0;
    character->unknown_2011 = 0;
    character->unknown_2013 = 0;
    character->unknown_2014 = 0;
    character->unknown_2016 = 0;
    character->unknown_2017 = 0;
    character->unknown_2018 = 0;
    character->unknown_2019 = 0;
    character->unknown_201A = 0;
    character->unknown_201B = 0;
    character->unknown_201C = 0;
    character->unknown_1FE6 = 0;
    character->unknown_1FE8 = 0;
    character->unknown_1FEA = 0;
    character->unknown_1FEC = 0;
    character->unknown_1FEE = 0;
    character->unknown_1FF0 = 0;
    character->unknown_201E = 0;
    character->unknown_201F = 0;
    character->unknown_2020 = 0;
    func_001DFBD0(character);
    reset_character_animation_record_resources(character, 1);
    reset_character_animation_action_record(character);
    release_character_animation_rpc_state_if_active(character);
    set_character_animation_rpc_state_to_empty(character);
    reset_character_animation_state_queue(character);
    reset_character_animation_word_queue(character);
    reset_character_animation_event_state(character, 0);
    stop_character_timed_flag_state(character);
    evaluate_character_animation_condition(character, 1);
    if (*character->condition != 0) {
        character->unknown_1A58 = *character->condition;
        evaluate_character_animation_condition(character, 2);
        character->unknown_1A58 = 0;
    }
}
