#include "m2c_prelude.h"

typedef struct Place {
    u8 unknown_00[2];
    s8 name;
    u8 unknown_03[9];
    s8 position;
    s8 picture;
    s16 time;
    s32 resource;
    u8 unknown_14[8];
} Place;

typedef struct Resource {
    u8 unknown_00[2];
    s16 picture;
    s32 resource;
} Resource;

typedef struct Wheel {
    u8 unknown_000[9];
    s8 side;
    u8 unknown_00A[2];
    s8 count;
    u8 unknown_00D[0x13];
    s32 turn;
    u8 unknown_024[4];
    Place *selected;
    Place places[39];
    Resource resources[1];
} Wheel;

extern void func_003037C0(Place *, s8);

/* Turns the wheel at once until the place with this name is in front. */
void func_00303410(Wheel *wheel, s16 name)
{
    Place *place = 0;
    s8 count = wheel->count;
    s32 turn;
    s32 i;
    s32 j;

    for (i = 0; i < count; i++) {
        if (wheel->places[i].name == name) {
            place = &wheel->places[i];
            break;
        }
    }
    if (place == 0)
        return;
    wheel->selected = place;
    turn = -place->position;
    for (j = 0; j < wheel->count; j++) {
        Place *other = &wheel->places[j];
        s8 total = wheel->count;

        other->position = (total + (other->position + turn)) % total;
        other->resource = wheel->resources[wheel->places[j].position].resource;
        other->time = 0;
        other->picture = wheel->resources[wheel->places[j].position].picture;
        func_003037C0(other, wheel->side);
    }
    wheel->turn = 0;
}
