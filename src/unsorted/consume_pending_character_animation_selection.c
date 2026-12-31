#include "m2c_prelude.h"

typedef struct Character {
    u8 unknown_0000[0xB70];
    s32 motion;
    u8 unknown_0B74[0x13E];
    u16 flags;
    s16 unknown_0CB4;
    s16 unknown_0CB6;
    u8 unknown_0CB8[0x698];
    s32 side;
    u8 unknown_1354[0x514];
    s32 unknown_1868;
    u8 unknown_186C[0x40];
    s32 unknown_18AC;
    u8 unknown_18B0[0x208];
    s16 pending;
    u8 unknown_1ABA[0x53E];
    s8 action;
    s8 mirrored;
    u8 unknown_1FFA[0x19];
    s8 mode;
} Character;

typedef struct Event {
    s32 mask;
    s32 unknown_04;
    s16 values[4];
} Event;

extern u8 *g_render_data_base;
extern void dispatch_character_operation_callback(s32, Event *);
extern void set_character_animation_transform(Character *);
extern void dispatch_character_state_action(Character *, s32);

void consume_pending_character_animation_selection(Character *character)
{
    if (*(s16 *)(g_render_data_base + 0x8984) != 0 || character->pending <= 0 || character->action == -1)
        return;
    if (character->mode == 3)
        character->unknown_18AC = 0;
    if ((character->flags & 3) == 0 || character->motion == character->pending ||
        character->motion == character->pending + 0x100)
        return;
    {
        Event event;

        event.mask = 1 << character->side;
        event.values[character->side] = 0;
        dispatch_character_operation_callback(0, &event);
        character->unknown_0CB6 = 2;
        character->unknown_0CB4 = 1;
        character->unknown_1868 = 1;
        set_character_animation_transform(character);
        character->motion = character->pending;
        if (character->mirrored != 0)
            character->motion += 0x100;
        dispatch_character_state_action(character, 15);
    }
}
