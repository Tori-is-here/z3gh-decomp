#include "m2c_prelude.h"

typedef struct Character {
    u8 unknown_0000[0x13A4];
    s16 unknown_13A4;
} Character;

typedef struct Slot {
    Character *character;
    u8 unknown_0004[0x4C];
    s16 unknown_0050;
    u8 unknown_0052[0x1FDE];
} Slot;

typedef struct Render {
    u8 unknown_0000[0x1B84];
    Slot slots[3];
    u8 unknown_7C14[0xD24];
    s32 state;
    s32 mode;
    s32 selected;
    u8 unknown_8944[8];
    s32 unknown_894C;
    s32 unknown_8950;
} Render;

extern Render *g_render_data_base;
extern void func_0022AA80(s32, s32);
extern void select_character_audio_variant_and_request(s32, s32);
extern void configure_pending_character_audio_route_fade(void);

static inline s32 get_side(Render *render)
{
    s32 side = 0;

    if (render->selected >= 0) {
        Slot *slot = &render->slots[render->selected];

        Character *character = slot->character;

        if (!(slot->unknown_0050 <= -1) && character->unknown_13A4 <= -1)
            side = 1;
        if (slot->unknown_0050 <= -1 && !(character->unknown_13A4 <= -1))
            side = 2;
    }
    return side;
}

static inline s32 get_track(Render *render)
{
    s32 tracks[6] = {21, 22, 23, 25, 27, 37};

    return tracks[render->mode];
}

static inline s32 get_voice(Render *render)
{
    s32 voices[6] = {2, 4, 3, 5, 6, 13};

    return voices[render->mode];
}

void func_001AFBE0(void)
{
    Render *render = g_render_data_base;
    s32 voice;

    render->state = 5;
    render->unknown_894C = 0;
    render->unknown_8950 = 0;
    func_0022AA80(get_track(render), 0);
    voice = get_voice(render);
    if (voice >= 0) {
        select_character_audio_variant_and_request(voice, get_side(render));
        if (render->mode == 5)
            configure_pending_character_audio_route_fade();
    }
}
