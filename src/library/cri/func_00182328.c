#include "common.h"

typedef struct Player {
    u8 pad_00[0x188];
    void *unknown_188;
    u8 pad_18C[0x274];
} Player;

typedef struct Library {
    u8 pad_00[0x54];
    s32 count;
    Player *players;
} Library;

extern Library D_004394F0;

void func_00182328(void)
{
    s32 i;
    Player *player = D_004394F0.players;

    for (i = 0; i < D_004394F0.count; i++, player++)
        player->unknown_188 = (void *)1;
}
