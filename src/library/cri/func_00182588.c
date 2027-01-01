#include "common.h"

typedef struct Player {
    u8 pad_00[0x188];
    s32 unknown_188;
    u8 pad_end[0x274];
} Player;

typedef struct Library {
    u8 pad_00[0x54];
    s32 count;
    Player *players;
} Library;

extern Library D_004394F0;

Player *func_00182588(void)
{
    s32 i;
    s32 count = D_004394F0.count;
    Player *player = D_004394F0.players;

    for (i = 0; i < count; i++, player++)
        if (player->unknown_188 == 1)
            return player;
    return NULL;
}
