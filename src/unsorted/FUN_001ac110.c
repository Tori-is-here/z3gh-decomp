#include "m2c_prelude.h"

/* Tells whether the button is pressed on a pad that belongs to a character, or on any pad if none does. */
typedef struct Character {
    u8 unknown_0000[0x13A4];
    s16 pad;
    u8 unknown_13A6[0xC8A];
} Character;

typedef struct Context {
    u8 unknown_0000[0x830];
    Character characters[4];
    u8 unknown_88F0[0x28];
    s32 count;
} Context;

typedef struct Pad {
    u8 unknown_00[0xE];
    u16 pressed;
    u8 unknown_10[0xA8];
} Pad;

extern u8 *g_render_data_base;
extern Pad D_00586640[];

static inline s32 get_pad(Character *character)
{
    return character->pad;
}

s32 FUN_001ac110(void)
{
    Character *characters;
    s32 count;
    s32 active;
    s32 port;
    s32 slot;
    Context *context;
    s32 i;

    context = (Context *)g_render_data_base;
    active = 0;
    characters = context->characters;
    count = *(s32 *)(g_render_data_base + 0x8918);
    for (i = 0; i < count; i++) {
        if (get_pad(&characters[i]) > -1)
            active++;
    }
    for (port = 0; port < 4; port++) {
        for (slot = 0; slot < 2; slot++) {
            s32 pad;
            s32 found;
            s32 i;

            pad = ((port & 3) * 2) | (slot & 1);
            found = -1;
            for (i = 0; i < context->count; i++) {
                if (pad == get_pad(&characters[i])) {
                    found = i;
                    break;
                }
            }
            if (found < 0 && active > 0)
                continue;
            if (D_00586640[pad].pressed & 8)
                return 1;
        }
    }
    return 0;
}
