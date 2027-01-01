#include "common.h"

typedef struct Player {
    u8 pad_00[0x188];
    s32 unknown_188;
    u8 pad_18C[4];
    s32 unknown_190[1];
    u8 pad_194[0x26C];
} Player;

typedef struct Library {
    u8 pad_00[0x54];
    s32 count;
    Player *players;
} Library;

extern Library D_004394F0;

void func_00182800(s32 arg0, s32 arg1)
{
    s32 count = D_004394F0.count;
    Player *player = D_004394F0.players;
    s32 i;

    for (i = 0; i < count; i++) {
        if (player->unknown_188 == 2)
            player->unknown_190[arg0] = arg1;
        player++;
    }
}
