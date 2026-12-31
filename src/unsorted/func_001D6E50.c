#include "m2c_prelude.h"

typedef struct Skill {
    u8 unknown_00[0x15];
    u8 kind;
    s16 power;
    s16 cost;
    u8 unknown_1A[0xE];
} Skill;

typedef struct Loadout {
    u8 unknown_00[0x34];
    s16 count;
    s16 skills[1];
} Loadout;

typedef struct Fighter {
    u8 unknown_0000[0x17C0];
    f32 health;
    u8 unknown_17C4[0x530];
    Loadout *loadout;
    u8 unknown_1CF8[0x2C0];
    f32 bonus;
    u8 unknown_1FBC[0x34];
    s16 action;
    u8 unknown_1FF2[0x3E];
} Fighter;

typedef struct Glow {
    f32 alpha;
    s32 flags;
    s32 colors[2];
} Glow;

extern u8 *g_render_data_base;
extern Skill g_character_action_metadata_records[];
extern f32 sinf(f32);
extern void insert_character_state_record_by_unsigned_key(Fighter *, Glow *);

static inline Skill *get_skill(s32 number)
{
    return number == 0 ? NULL : &g_character_action_metadata_records[number];
}

static inline u8 get_kind(s32 number)
{
    Skill *skill = get_skill(number);
    return skill != NULL ? skill->kind : 0;
}

static inline f32 absolute(f32 value)
{
    return value < 0.0f ? -value : value;
}

/* Takes health away from a fighter over time and makes it glow while it does. */
void func_001D6E50(Fighter *fighter)
{
    u8 *render = g_render_data_base;
    Fighter *other = (Fighter *)(render + 0x830);
    f32 damage = 0.0f;
    s32 i;
    for (i = 0; i < fighter->loadout->count; i++) {
        Skill *skill;
        if (fighter->loadout->skills[i] <= 0)
            break;
        skill = &g_character_action_metadata_records[fighter->loadout->skills[i]];
        if (skill->kind == 5) {
            if (fighter->health > 500.0f)
                fighter->health -= *(f32 *)(render + 0x8930) * skill->cost;
            break;
        }
    }
    if (get_kind(fighter->action) != 0x6F) {
        s32 i, j;
        for (i = 0; i < *(s32 *)(render + 0x8918); i++, other++) {
            for (j = 0; j < other->loadout->count; j++) {
                Skill *skill;
                if (other->loadout->skills[j] <= 0)
                    break;
                skill = &g_character_action_metadata_records[other->loadout->skills[j]];
                if (skill->kind == 20)
                    damage += skill->power * (100.0f + other->bonus) / 100.0f;
            }
        }
    }
    if (*(s16 *)(g_render_data_base + 0x7F8) == 3)
        damage += 1.0f;
    if (damage > 0.0f) {
        Glow glow;
        f32 wave;
        damage *= *(f32 *)(render + 0x8930);
        if (fighter->health > 500.0f)
            fighter->health -= damage;
        wave = absolute(sinf(3.1415927f * (*(f32 *)(render + 0x8958) / 120.0f)));
        glow.alpha = 0.2f * (1.0f - wave) + 0.5f * wave;
        glow.flags = 0x4000;
        glow.colors[0] = 0xC000C0;
        glow.colors[1] = 0xC000C0;
        insert_character_state_record_by_unsigned_key(fighter, &glow);
    }
}
