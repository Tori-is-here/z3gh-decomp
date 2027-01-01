#include "common.h"

typedef struct Player {
    s16 used;
    u8 pad_02[6];
    void *decoder;
    u8 pad_0C[0x2C];
    s32 unknown_38;
    s32 unknown_3C;
    s32 unknown_40;
    s32 unknown_44;
    u8 pad_48[0x30];
    void (*unknown_78)(void);
    struct Player *unknown_7C;
    void (*unknown_80)(void);
    struct Player *unknown_84;
    u8 pad_88[0x44];
    s32 unknown_CC;
    u8 unknown_D0[16];
    s16 unknown_E0;
    s16 unknown_E2;
    s16 unknown_E4;
    u8 pad_E6[14];
} Player;

extern Player D_003B78A8[];

void *memset(void *, s32, u32);
void *ADXPD_Create(void);
void func_00151C68(Player *);
void func_00151AD8(void);
void func_00151B08(void);

Player *func_00151B28(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
    s32 i;
    Player *player;

    for (i = 0; i < 16; i++) {
        if (D_003B78A8[i].used == 0)
            break;
    }
    if (i == 16)
        return NULL;
    player = &D_003B78A8[i];
    memset(player, 0, sizeof(Player));
    player->used = 1;
    player->decoder = ADXPD_Create();
    if (player->decoder == NULL) {
        func_00151C68(player);
        return NULL;
    }
    player->unknown_38 = arg0;
    player->unknown_3C = arg1;
    player->unknown_40 = arg2;
    player->unknown_44 = arg3;
    player->unknown_78 = func_00151AD8;
    player->unknown_7C = player;
    player->unknown_80 = func_00151B08;
    player->unknown_84 = player;
    player->unknown_CC = 0;
    player->unknown_E0 = 0;
    player->unknown_E2 = -128;
    player->unknown_E4 = -128;
    memset(player->unknown_D0, 0, 16);
    return player;
}
