#include "common.h"

typedef struct Player {
    s32 unknown_00;
    u8 pad_04[0x6DC];
} Player;

typedef struct Library {
    u8 pad_00[0x40];
    s32 count;
    Player *players;
} Library;

extern Library D_00439490;

Player *func_0017C660(void)
{
    s32 i;
    s32 count = D_00439490.count;
    Player *player = D_00439490.players;

    for (i = 0; i < count; i++, player++)
        if (player->unknown_00 == 1)
            return player;
    return NULL;
}
