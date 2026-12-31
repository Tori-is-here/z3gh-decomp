#include "m2c_prelude.h"

typedef struct Character {
    u8 unknown_0000[0x650];
    f32 x;
    f32 y;
    f32 z;
    u8 unknown_065C[0x4D0];
    s32 effect_count;
    s32 effects[19];
    void *light;
    u8 unknown_0B80[0x13F];
    s8 unknown_0CBF;
    u8 unknown_0CC0[0xB88];
    f32 ground;
    u8 unknown_184C[0x48];
    f32 shade;
} Character;

typedef struct Query {
    Character *character;
    s32 unknown_4;
    s16 index;
    f32 light;
} Query;

typedef struct Record {
    f32 value;
    s32 id;
    s32 unknown_8;
    s32 unknown_C;
} Record;

typedef struct Render {
    u8 unknown_0000[0x8930];
    f32 speed;
} Render;

extern Render *g_render_data_base;
extern f32 query_collision_height(Query *, f32, f32);
extern s32 read_character_light_mode_entry(void *);
extern void insert_character_state_record_by_unsigned_key(Character *, Record *);
extern void func_0021A2E0(s32, Character *);

static inline f32 clamp(f32 value, f32 low, f32 high)
{
    return value > high ? high : (value < low ? low : value);
}

static inline f32 get_height(Character *character, Query *query, f32 z, f32 x)
{
    query->character = character;
    query->unknown_4 = 0;
    query->index = -1;
    return query_collision_height(query, x, z);
}

void func_001D9D30(Character *character)
{
    Query query;
    Record record;
    s32 mode;
    s32 i;

    character->ground = get_height(character, &query, character->z, character->x);
    mode = read_character_light_mode_entry(character->light);
    character->shade += g_render_data_base->speed * (0.05f * (1.0f - query.light - character->shade));
    character->shade = clamp(character->shade, 0.0f, 1.0f);
    if (mode != 3 && mode != 4) {
        record.value = character->shade;
        record.id = 0x5000;
        record.unknown_8 = 0;
        record.unknown_C = 0;
        insert_character_state_record_by_unsigned_key(character, &record);
    }
    character->unknown_0CBF = 0;
    if (character->effect_count != 0) {
        for (i = 0; i < character->effect_count; i++)
            func_0021A2E0(character->effects[i], character);
    }
}
