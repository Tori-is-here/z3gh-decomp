#include "m2c_prelude.h"

typedef struct Context {
    u8 unknown_00[0x20];
    s32 request;
} Context;

typedef struct Picture {
    s16 unknown_00;
    s16 unknown_02;
    u8 unknown_04[0x10];
} Picture;

typedef struct Table {
    s32 files[53];
    u8 unknown_D4[2];
    Picture pictures[1];
} Table;

typedef struct Slot {
    s32 unknown_00;
    u8 unknown_04[0x10];
    s32 request;
    s32 is_ready;
} Slot;

typedef struct Character {
    u8 unknown_0000[0x1350];
    s32 number;
    u8 unknown_1354[0x9A4];
    Table *table;
    u8 unknown_1CFC[0x10];
    s8 costumes[0xAC];
    Context *contexts[16];
    Slot slots[9];
    u8 unknown_1EF4[4];
    s32 request;
} Character;

extern Context *create_character_resource_context(s32, s32, s32, s32, s32);
extern s32 queue_file_read_by_id(s32, s32, s32);

static inline s32 load_context(Character *character, s32 index)
{
    Context *context;
    Picture *picture;

    if (character->contexts[index] != 0)
        return 0;
    picture = &character->table->pictures[index];
    context = create_character_resource_context(picture->unknown_00, picture->unknown_02,
                                                character->costumes[index], character->number, 0);
    if (context != 0) {
        character->request = context->request;
        character->contexts[index] = context;
        return character->request;
    }
    return 0;
}

static inline s32 load_file(Character *character, s32 index)
{
    Slot *slot = &character->slots[index];
    s32 result = 0;

    if (slot->is_ready != 0)
        return 0;
    if (slot->unknown_00 != 0 || slot->request != 0)
        return 0;
    if (character->table->files[index] != -1) {
        result = queue_file_read_by_id(character->table->files[index], 0, 1);
        slot->request = result;
        character->request = result;
    }
    return result;
}

/* Starts to load what a character needs for one of its forms. */
s32 request_character_render_slot_resource(Character *character, s32 index)
{
    s32 first = load_context(character, index);
    s32 second = load_file(character, index);

    return second != 0 ? second : first;
}
