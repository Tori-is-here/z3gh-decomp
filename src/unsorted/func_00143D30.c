#include "m2c_prelude.h"
typedef struct Player Player;
typedef struct PlayerFunctions {
    u8 unknown_00[0x2C];
    void (*set_volume)(Player *, s32);
} PlayerFunctions;
struct Player { PlayerFunctions *functions; };
typedef struct Slot { Player *player; u8 unknown_04[0x10C]; } Slot;
extern Slot sofdec_playback_slots[];
extern f32 MEM_CopySq4_0011F5F8(f32);
void func_00143D30(s32 number, f32 gain)
{
    s32 i;
    Slot *slot;
    s32 volume;

    if (number != -1) {
        slot = &sofdec_playback_slots[number];
        if (slot->player) {
            if (gain <= 0.0001f)
                volume = -999;
            else
                volume = (s32)(200.0f * MEM_CopySq4_0011F5F8(gain));
            slot->player->functions->set_volume(slot->player, volume);
        }
    } else {

        for (i = 0, slot = sofdec_playback_slots; i <= 0; i++, slot++) {
            if (slot->player) {
                if (gain <= 0.0001f)
                    volume = -999;
                else
                    volume = (s32)(200.0f * MEM_CopySq4_0011F5F8(gain));
                slot->player->functions->set_volume(slot->player, volume);
            }
        }
    }
}
