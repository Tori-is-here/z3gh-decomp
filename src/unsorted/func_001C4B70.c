#include "m2c_prelude.h"

typedef struct Key {
    s16 held;
    s16 direction;
} Key;

typedef struct Entry {
    Key *key;
    u8 unknown_04[0xC];
} Entry;

typedef struct Query {
    u8 unknown_000[0x44];
    s16 unknown_044;
    u8 unknown_046[0x1BE];
    Entry entries[31];
    u8 unknown_3F4[4];
    s32 end;
    u8 unknown_3FC[4];
    s32 start;
} Query;

typedef struct Actor Actor;

struct Actor {
    u8 unknown_0000[0xBA4];
    s32 character;
    u8 unknown_0BA8[8];
    s16 *status;
    u8 unknown_0BB4[0x79C];
    s32 side;
    u8 unknown_1354[4];
    Actor *partner;
    u8 unknown_135C[4];
    Query query;
    u8 unknown_1764[0x5C];
    f32 unknown_17C0;
    f32 unknown_17C4;
    u8 unknown_17C8[0xC];
    f32 unknown_17D4;
    f32 unknown_17D8;
    u8 unknown_17DC[0x14];
    s32 unknown_17F0;
    u8 unknown_17F4[0xA4];
    s32 unknown_1898;
    u8 unknown_189C[0x1A4];
    f32 unknown_1A40;
    u8 unknown_1A44[4];
    s32 unknown_1A48;
    u8 unknown_1A4C[0x2A8];
    s16 *unknown_1CF4;
    s8 *unknown_1CF8;
    u8 unknown_1CFC[0x319];
    s8 is_partner;
};

typedef struct Record {
    u8 unknown_00[4];
    s32 unknown_04;
    s32 unknown_08;
    s32 unknown_0C;
    s32 unknown_10;
    s32 unknown_14;
    s32 unknown_18;
    u8 unknown_1C[0x22];
    s16 unknown_3E;
    s16 unknown_40;
    s16 unknown_42;
    u8 unknown_44[2];
    s16 held[32];
    s16 directions[32];
    u8 unknown_C6[0x22];
    s32 unknown_E8;
    f32 unknown_EC;
    f32 unknown_F0;
} Record;

extern s32 D_0044AF00[];
extern Record *func_0021EC70(s32);
extern s32 count_character_animation_selector_matches(Actor *, s32);
extern void *memset(void *, s32, u32);

static inline f32 get_cost(Actor *actor)
{
    if (*actor->status != 0 && count_character_animation_selector_matches(0, 27) > 0)
        return 0.0f;
    return actor->unknown_1CF8[actor->character * 20 + 0xDD] * 1000;
}

static inline s32 get_side(Actor *actor)
{
    return actor->is_partner != 0 ? actor->partner->side : actor->side;
}

static inline void record_keys(Record *record, Query *query)
{
    s32 i = query->start;
    s32 end = query->end;
    s32 count = 0;

    memset(record->held, 0, 0x40);
    memset(record->directions, 0, 0x40);
    while (i != end) {
        Entry *entry = &query->entries[i];

        if (entry->key != 0) {
            record->held[count] = entry->key->held;
            record->directions[count] = entry->key->direction;
        } else {
            record->held[count] = 0;
            record->directions[count] = 0;
        }
        i = (i + 1) & 0x1F;
        count++;
    }
}

void func_001C4B70(Actor *actor)
{
    Query *query = &actor->query;
    Record *record = func_0021EC70(actor->side);

    record->unknown_04 = actor->unknown_17C4;
    record->unknown_08 = actor->unknown_17C0;
    record->unknown_0C = actor->unknown_17D8;
    record->unknown_10 = actor->unknown_1A40 > 0.0f ? actor->unknown_17D8 : actor->unknown_17D4;
    record->unknown_14 = get_cost(actor);
    record->unknown_18 = actor->unknown_17F0;
    record->unknown_3E = query->unknown_044;
    record->unknown_40 = actor->unknown_1CF4[15] - actor->unknown_1898;
    record->unknown_42 = D_0044AF00[get_side(actor)];
    if (actor->unknown_1A48 >= 0) {
        record->unknown_E8 = 1;
        record->unknown_EC = actor->unknown_1A40;
        record->unknown_F0 = 1800.0f;
    } else {
        record->unknown_E8 = 0;
    }
    record_keys(record, query);
}
