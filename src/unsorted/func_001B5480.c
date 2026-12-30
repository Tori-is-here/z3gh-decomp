#include "m2c_prelude.h"

extern u8 *g_render_data_base;
extern s32 count_matching_character_mask_entries(s32);
extern s32 func_001E9C40(void *);
extern void set_character_animation_scale_by_key(s32, f32);
extern void update_character_contact_query_state(void *, s32);
typedef struct Character { u8 unknown_0000[0x44]; f32 height; u8 unknown_0048[0xC54]; f32 rate; f32 charge; u8 unknown_0CA4[0x6AC]; s32 key; u8 unknown_1354[0x50]; s16 mask; u8 unknown_13A6[0x416]; s32 unknown_17BC; u8 unknown_17C0[0x88]; f32 ground; u8 unknown_184C[0x60]; f32 stun; u8 unknown_18B0[0x749]; s8 flying; } Character;
void func_001B5480(Character *character)
{
    f32 step = *(f32 *)(g_render_data_base + 0x8930) * character->rate;

    if (*(s16 *)(g_render_data_base + 0x8984) == 0 && *(s8 *)(g_render_data_base + 0x8AF2) == 0) {
        f32 count;

        if (character->mask > -1)
            count = count_matching_character_mask_entries(character->mask);
        else
            count = func_001E9C40(character);
        if (count > 0.0f)
            character->charge += 0.05f * step * count;
        else
            character->charge -= 0.01f * step;
        character->charge = character->charge > 1.0f ? 1.0f : character->charge < 0.0f ? 0.0f : character->charge;
        character->stun -= 1.0f + 2.0f * character->charge;
        if (character->stun < 0.0f)
            character->stun = 0.0f;
        set_character_animation_scale_by_key(character->key, 1.0f + character->charge);
    } else {
        set_character_animation_scale_by_key(character->key, 0.0f);
    }
    update_character_contact_query_state(character, 0);
    if (!character->flying)
        character->height = character->ground;
    character->unknown_17BC = 0;
}
