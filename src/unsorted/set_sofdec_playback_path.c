#include "m2c_prelude.h"

typedef struct Player Player;

typedef struct PlayerFunctions {
    void *unknown_00[6];
    void (*open)(Player *, const char *);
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
extern void func_0018A638(Player *, const char *);
extern char *strcpy_001283D8(char *, const char *);

s32 set_sofdec_playback_path(s32 number, const char *path, s32 loop, s32 volume)
{
    Slot *slot = &sofdec_playback_slots[number];

    if (slot->player == 0)
        return -1;
    if (volume != -1) {
        slot->player->functions->stop(slot->player);
        func_00189370(slot->player, volume);
    }
    if (loop != -1)
        slot->player->functions->open(slot->player, path);
    else
        func_0018A638(slot->player, path);
    strcpy_001283D8(slot->path, path);
    slot->frame = -1;
    slot->state = 0;
    if (loop != -1)
        slot->loop = loop - 1;
    else
        slot->loop = -1;
    return 0;
}
