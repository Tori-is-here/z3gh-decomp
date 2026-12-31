#include "m2c_prelude.h"

typedef struct Pad {
    u8 unknown_00[0xE];
    u16 held;
    u8 unknown_10[0x5E];
    u16 repeated;
    u8 unknown_70[0x48];
} Pad;

extern Pad g_pads[];

/* Counts how many of the eight direction and action buttons a player holds. */
s32 count_matching_character_mask_entries(s32 player)
{
    s32 count = 0;
    u16 masks[9] = {0x10, 0x20, 0x40, 0x80, 0x1000, 0x2000, 0x4000, 0x8000, 0};
    s32 i;

    i = 0;
    if (masks[0] != 0) {
        do {
            u16 mask = masks[i];
            s32 buttons = g_pads[player].held;

            buttons |= g_pads[player].repeated;
            if (mask & buttons)
                count++;
            i++;
        } while (masks[i] != 0);
    }
    return count;
}
