#include "m2c_prelude.h"

typedef struct Player Player;

typedef struct PlayerFunctions {
    void *unknown_00[6];
    void *unknown_18;
    void (*stop)(Player *);
} PlayerFunctions;

struct Player {
    PlayerFunctions *functions;
};

typedef struct Slot {
    Player *player;
    u8 unknown_04[0x10];
    s8 state;
    u8 unknown_15[3];
    s32 frame;
    s32 loop;
    u8 unknown_20[0x6C];
    char path[0x84];
} Slot;

extern Slot sofdec_playback_slots[];
extern void func_00189370(Player *, s32);
extern void func_00186C20(Player *, s32, s32);
extern void func_0018A858(Player *, s32, s32);

s32 set_sofdec_playback_frame_parameter(s32 number, s32 frame, s32 loop, s32 volume)
{
    Slot *slot = &sofdec_playback_slots[number];

    if (slot->player == 0)
        return -1;
    if (volume != -1) {
        slot->player->functions->stop(slot->player);
        func_00189370(slot->player, volume);
    }
    if (loop != -1)
        func_00186C20(slot->player, frame >> 16, frame & 0xFFFF);
    else
        func_0018A858(slot->player, frame >> 16, frame & 0xFFFF);
    slot->path[0] = 0;
    slot->frame = frame;
    slot->state = 0;
    if (loop != -1)
        slot->loop = loop - 1;
    else
        slot->loop = -1;
    return 0;
}
