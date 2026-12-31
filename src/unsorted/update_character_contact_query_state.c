#include "m2c_prelude.h"

typedef struct Actor {
    u8 unknown_0000[0x650];
    f32 x;
    f32 y;
    f32 z;
    u8 unknown_065C[0x520];
    void *light;
    u8 unknown_0B80[0xCC8];
    f32 ground_height;
    u8 unknown_184C[0x48];
    f32 shade;
} Actor;
typedef struct Query {
    Actor *actor;
    s32 unknown_04;
    s16 unknown_08;
    f32 light;
} Query;
typedef struct StateRecord {
    f32 value;
    s32 key;
    s32 unknown_08;
    s32 unknown_0C;
} StateRecord;
typedef struct Render {
    u8 unknown_0000[0x8930];
    f32 frame_time;
} Render;
extern Render *g_render_data_base;
extern f32 query_collision_height(Query *, f32, f32);
extern s32 read_character_light_mode_entry(void *);
extern void insert_character_state_record_by_unsigned_key(Actor *, StateRecord *);

static inline f32 clamp(f32 value, f32 low, f32 high)
{
    return (value > high) ? high : (value < low) ? low : value;
}

void update_character_contact_query_state(Actor *actor, s32 is_shaded)
{
    Query query;
    StateRecord record;
    s32 mode;

    query.unknown_04 = 0;
    query.actor = actor;
    query.unknown_08 = -1;
    actor->ground_height = query_collision_height(is_shaded ? &query : 0, actor->x, actor->z);
    if (is_shaded) {
        mode = read_character_light_mode_entry(actor->light);
        actor->shade += g_render_data_base->frame_time * (0.05f * (1.0f - query.light - actor->shade));
        actor->shade = clamp(actor->shade, 0.0f, 1.0f);
        if (mode != 3 && mode != 4) {
            record.value = actor->shade;
            record.key = 0x5000;
            record.unknown_08 = 0;
            record.unknown_0C = 0;
            insert_character_state_record_by_unsigned_key(actor, &record);
        }
    }
}
