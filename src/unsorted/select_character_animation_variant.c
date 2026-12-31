#include "m2c_prelude.h"
#include <stddef.h>

typedef struct Variant {
    s16 unknown_00;
    s16 row;
    s16 column;
    s16 unknown_06;
    s32 unknown_08;
    s32 unknown_0C;
    s32 motion;
} Variant;
typedef struct Shared {
    u8 unknown_00[0xD4];
    Variant variants[1];
} Shared;
typedef struct Resource {
    u8 unknown_0000[0x1CF8];
    Shared *shared;
    u8 unknown_1CFC[0x10];
    s8 kinds[8];
    Variant variants[8];
    u16 own_variants;
    u8 unknown_1DB6[0x46];
    s32 tracks[8][7];
} Resource;
typedef struct Actor {
    u8 unknown_000[0x2C0];
    s32 track;
    s32 first_track;
    s32 unknown_2C8;
    u8 unknown_2CC[0x260];
    s32 unknown_52C;
    u8 unknown_530[0x1C];
    s32 animation;
    s32 kind;
    s32 selected;
    s32 requested;
    s32 group;
    Variant *variant;
    s32 motion;
    Resource *resource;
    u8 unknown_56C[0x100];
    s8 is_idle;
} Actor;
typedef struct Cell {
    s16 animation;
    s16 unknown_02;
    s32 unknown_04;
} Cell;
typedef struct Row {
    s32 group;
    s32 unknown_04[3];
    Cell cells[10];
} Row;
typedef struct Render {
    u8 unknown_000[0x824];
    s32 unknown_824;
} Render;
extern Row D_00400210[];
extern s32 D_003E0B20[];
extern Render *g_render_data_base;
extern s32 func_002A3950(s32, s32, s32);

void select_character_animation_variant(Actor *actor, s32 index)
{
    s8 *kind;
    u8 *resource = (u8 *)actor->resource;
    Shared *shared;
    Variant *variant;
    s32 animation;

    actor->selected = index;
    actor->requested = index;
    if (index >= 0) {
        shared = ((Resource *)resource)->shared;
        if (((Resource *)resource)->own_variants & (1 << index))
            variant = &((Resource *)resource)->variants[index];
        else
            variant = &shared->variants[index];
        actor->variant = variant;
        actor->animation = D_00400210[variant->row].cells[variant->column].animation;
        kind = (s8 *)(index + (s32)resource) + 0x1D0C;
        animation = func_002A3950(variant->row, variant->column, *kind);
        if (actor->animation == animation)
            actor->motion = variant->motion;
        else
            actor->motion = D_003E0B20[animation];
        actor->kind = *kind;
        actor->group = D_00400210[variant->row].group;
        actor->track = index != 0 ? ((s32 (*)[7])(resource + offsetof(Resource, tracks)))[index][0] : 0;
        actor->first_track = ((Resource *)resource)->tracks[0][0];
        actor->unknown_2C8 = g_render_data_base->unknown_824;
        return;
    }
    actor->unknown_52C = 0;
    actor->is_idle = 1;
}
