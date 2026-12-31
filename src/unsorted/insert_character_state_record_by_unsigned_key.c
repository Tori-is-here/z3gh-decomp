#include "m2c_prelude.h"
typedef struct Record { f32 time; u32 priority; s32 unknown_08; s32 unknown_0C; } Record;
typedef struct Actor { u8 unknown_0000[0x1870]; s32 record_count; Record records[2]; } Actor;
extern void *memcpy(void *, const void *, u32);
void insert_character_state_record_by_unsigned_key(Actor *actor, Record *record)
{
    s32 position;
    s32 i;

    if (record->time <= 0.0f)
        return;
    for (position = 0; position < 2; position++) {
        if (record->priority < actor->records[position].priority)
            break;
    }
    if (position == 2)
        return;
    for (i = position + 1; i < 2; i++)
        memcpy(&actor->records[i], &actor->records[i - 1], sizeof(Record));
    memcpy(&actor->records[position], record, sizeof(Record));
    actor->record_count++;
    actor->record_count = actor->record_count < 2 ? actor->record_count : 2;
}
