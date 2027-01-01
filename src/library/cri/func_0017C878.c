#include "common.h"

typedef struct Player {
    s32 state;
    u8 pad_04[0x14];
    void *unknown_18[4];
    u8 pad_28[0x6B8];
} Player;

typedef struct Library {
    u8 pad_00[0x40];
    s32 count;
    Player *players;
} Library;

extern Library D_00439490;

void func_0017C878(s32 arg0, void *arg1)
{
    s32 i;
    Player *player = D_00439490.players;

    for (i = 0; i < D_00439490.count; i++, player++)
        if (player->state == (s32)2)
            player->unknown_18[arg0] = arg1;
}
