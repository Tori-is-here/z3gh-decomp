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

void func_0017C488(void)
{
    s32 count = D_00439490.count;
    Player *player = D_00439490.players;
    s32 i;

    for (i = 0; i < count; i++) {
        player->unknown_00 = 1;
        player++;
    }
}
