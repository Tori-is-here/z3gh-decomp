#include "m2c_prelude.h"
#include "vu_inline.h"

typedef struct Command {
    u8 unknown_00[0x2C];
    s32 *arguments;
} Command;

typedef struct Record {
    u8 unknown_0000[0x11E1];
    s8 character;
    s8 form;
    s8 costume;
    u8 unknown_11E4[4];
    s8 levels[6];
    u8 unknown_11EE[2];
    s16 capsules[7];
    u8 unknown_11FE[0x12];
} Record;

typedef struct Records {
    u8 unknown_00[0x80];
    Record records[1];
} Records;

typedef struct Opponent {
    s32 health;
    s32 guard_level;
    s32 first_level;
    s32 second_level;
    s32 third_level;
    s32 fourth_level;
    s32 unknown_18;
    s32 form;
    s32 costume;
    s32 unknown_24;
    s32 capsule_count;
    s32 capsules[7];
    s32 last_form;
    s32 unknown_4C;
    s32 event;
    s32 unknown_54;
    s32 center[3];
    s32 position[3];
    s32 unknown_70;
    s32 unknown_74;
    s32 unknown_78;
    s32 time_limit;
    s32 unknown_80;
    s32 unknown_84;
    s32 unknown_88;
    s32 unknown_8C;
    s32 unknown_90;
    s32 unknown_94;
} Opponent;

typedef struct Slot {
    void *file;
    s8 *data;
    s32 *header;
    u8 *tables;
    s32 character;
    Opponent *opponents[8];
} Slot;

typedef struct Fighter {
    f32 position[4];
    s16 character;
    s16 costume;
    s16 form;
    s16 last_form;
    s16 unknown_18;
    s16 player;
    s16 unknown_1C;
    s16 unknown_1E;
    s32 unknown_20;
    s32 health;
    s32 max_health;
    s32 guard;
    s32 max_guard;
    s16 capsule_count;
    s16 capsules[7];
    s16 levels[5];
    s16 unknown_4E;
} Fighter;

typedef struct Fight {
    f32 center[4];
    Fighter fighters[4];
    s16 unknown_150;
    s16 unknown_152;
    s16 unknown_154;
    s16 unknown_156;
    s16 number;
    s16 unknown_15A;
    s32 time_limit;
    u8 unknown_160[8];
    s16 unknown_168;
    s16 unknown_16A;
    s16 unknown_16C;
    s16 unknown_16E;
    s16 unknown_170;
} Fight;

typedef struct Event {
    s32 number;
    s32 unknown_04;
    s32 unknown_08;
    s32 player;
    s32 opponent;
} Event;

typedef struct Capsules {
    s32 count;
    s32 items[7];
} Capsules;

typedef struct Save {
    u8 unknown_00[0x26];
    s8 player;
} Save;

typedef struct Story {
    u8 unknown_00[0x14];
    s32 scene;
} Story;

extern s8 D_004C6F10[];
extern Records D_0049C020;
extern Slot D_0055FA90[][2];
extern Fight D_0055FB60;
extern s16 D_0055FA80[7];
extern Save D_0046A5B0;
extern const s16 D_0040D4D0[], D_0040D500[], D_0040D530[], D_0040D560[], D_0040D590[], D_0040D5C0[];
extern const s16 D_00422B80[];
extern Event D_004C71A0;
extern s16 D_00496098[];
extern Story *D_00428480;
extern void func_00272000(Capsules *, s32);

static inline s32 get_character(s32 number)
{
    if (number < 22)
        return number;
    if (number < 26)
        return number + 5;
    return number + 6;
}

static inline s32 get_portrait(s32 character)
{
    s32 portrait;

    if (character < 0x40) {
        portrait = D_00422B80[character];
    } else {
        portrait = character - 0x1A;
        if (character == 0x46 || character == 0x47)
            portrait = 0x2A;
        else if (character == 0x5D)
            portrait = 7;
    }
    return portrait;
}

/* Sets up one side of a story fight, from the player's record or from the scene's file. */
s32 func_002A9BA0(s32 **script, Command *command)
{
    Save *save = &D_0046A5B0;
    s32 side = (command->arguments[0] + 1) & 1;
    s32 i;
    u8 *base = (u8 *)&D_0049C020;
    Record *record = (Record *)(base + D_004C6F10[0] * 0x1210 + 0x80);
    s32 is_ready = 1;
    Fight *fight = &D_0055FB60;
    Slot *slot = &D_0055FA90[**script][side];

    if (slot->file == NULL) {
        Fighter *fighter = &fight->fighters[(side + 1) & 1];
        Fighter *source = &fight->fighters[0];
        s16 health, guard, second, first, fourth, third;
        Capsules capsules;

        fighter->character = record->character;
        fighter->costume = record->costume;
        fighter->form = record->form;
        fighter->player = save->player;
        fighter->unknown_1C = 0;
        fighter->unknown_1E = is_ready;
        health = *(u16 *)&D_0040D4D0[((Record *)record)->levels[0]];
        guard = D_0040D500[record->levels[1]];
        first = D_0040D530[record->levels[2]];
        second = D_0040D560[record->levels[3]];
        third = D_0040D590[record->levels[4]];
        fourth = D_0040D5C0[record->levels[5]];
        fighter->health = health + 3000;
        fighter->max_health = health + 3000;
        fighter->guard = -1;
        fighter->max_guard = 7000;
        capsules.count = 0;
        for (i = 0; i < 7; i++) {
            D_0055FA80[i] = record->capsules[i];
            if (record->capsules[i] != -1)
                capsules.count += 1;
            capsules.items[i] = record->capsules[i];
        }
        func_00272000(&capsules, 0x40);
        fighter->capsule_count = 0;
        for (i = 0; i < 7; i++) {
            if (capsules.items[i] != -1)
                fighter->capsule_count++;
            fighter->capsules[i] = capsules.items[i];
        }
        fighter->levels[0] = first;
        fighter->levels[1] = second;
        fighter->levels[2] = third;
        fighter->levels[3] = guard;
        fighter->levels[4] = fourth;
        fighter->character = get_character(fighter->character);
        vu_copy(fighter->position, source->position);
        if (fighter->character == 7 && record->form == 3) {
            fighter->form = 4;
            fighter->last_form = 4;
        } else if (fighter->character == 0x28) {
            fighter->last_form = 1;
        }
        {
            Event *event = &D_004C71A0;

            event->player = get_portrait(get_character(((Record *)record)->character));
        }
        return 1;
    } else {
        Opponent *opponent;
        Event *event;
        s32 limit;
        s32 character;
        s32 number;
        Fighter *fighter;

        number = D_00496098[0];
        fighter = &fight->fighters[(side + 1) & 1];
        character = slot->character;
        fight->number = number;
        opponent = slot->opponents[number];
        switch (character) {
        case 0x5D:
            character = 7;
            break;
        case 0x5E:
        case 0x5F:
        case 0x60:
        case 0x61:
        case 0x62:
        case 0x63:
        case 0x64:
        case 0x65:
            character = 0x21;
            break;
        case 0x67:
            character = 0x26;
            break;
        }
        fighter->character = character;
        fighter->costume = opponent->costume;
        fighter->form = opponent->form;
        fighter->last_form = opponent->last_form;
        fighter->unknown_1C = opponent->unknown_18;
        fighter->unknown_1E = opponent->unknown_24;
        fighter->capsule_count = opponent->capsule_count;
        for (i = 0; i < 7; i++)
            fighter->capsules[i] = opponent->capsules[i];
        if (side == 0) {
            fighter->player = -1;
            if (opponent->health >= 0x4000) {
                fighter->health = opponent->health >> 13;
                fighter->max_health = opponent->health >> 13;
            } else {
                fighter->health = opponent->health + 3000;
                fighter->max_health = opponent->health + 3000;
            }
            fighter->guard = -1;
            fighter->max_guard = 7000;
            fighter->levels[0] = opponent->first_level;
            fighter->levels[1] = opponent->second_level;
            fighter->levels[2] = opponent->third_level;
            fighter->levels[3] = opponent->guard_level;
            fighter->levels[4] = opponent->fourth_level;
        } else {
            fighter->player = save->player;
            {
                s16 first, third, second, fourth, guard;

                guard = *(u16 *)&D_0040D500[record->levels[1]];
                first = *(u16 *)&D_0040D530[record->levels[2]];
                second = *(u16 *)&D_0040D560[record->levels[3]];
                third = *(u16 *)&D_0040D590[record->levels[4]];
                fourth = *(u16 *)&D_0040D5C0[record->levels[5]];
                fighter->health = D_0040D4D0[((Record *)record)->levels[0]] + 3000;
                fighter->max_health = D_0040D4D0[((Record *)record)->levels[0]] + 3000;
                fighter->guard = -1;
                fighter->max_guard = 7000;
                fighter->levels[0] = first;
                fighter->levels[1] = second;
                fighter->levels[2] = third;
                fighter->levels[3] = guard;
                fighter->levels[4] = fourth;
            }
            for (i = 0; i < 7; i++)
                D_0055FA80[i] = opponent->capsules[i];
            {
                Event *event = &D_004C71A0;

                event->player = get_portrait(slot->character);
            }
        }
        fight->center[0] = opponent->center[0];
        fight->center[1] = opponent->center[1];
        fight->center[2] = opponent->center[2];
        fight->center[3] = 1.0f;
        fighter->position[0] = opponent->position[0];
        fighter->position[1] = opponent->position[1];
        fighter->position[2] = opponent->position[2];
        fighter->position[3] = 1.0f;
        fight->unknown_152 = 0;
        fight->unknown_154 = opponent->unknown_70;
        fight->unknown_156 = opponent->unknown_74;
        fight->unknown_15A = opponent->unknown_78;
        limit = opponent->time_limit;
        if (limit <= 0)
            limit = -2;
        fight->time_limit = limit;
        fight->unknown_168 = opponent->unknown_80;
        fight->unknown_16A = opponent->unknown_88;
        fight->unknown_16C = opponent->unknown_8C;
        fight->unknown_16E = opponent->unknown_90;
        fight->unknown_170 = opponent->unknown_94;
        event = &D_004C71A0;
        if (opponent->event > 0) {
            event->number = opponent->event;
            event->unknown_04 = opponent->unknown_54;
            event->unknown_08 = opponent->unknown_84;
            character = slot->character;
            if ((D_00428480->scene == 0x157E0002 || D_00428480->scene == 0x15860002) && character == 0)
                character = 0x14;
            event->opponent = get_portrait(character);
        }
        return 1;
    }
}
