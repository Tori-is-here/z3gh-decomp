#include "common.h"

typedef struct Config {
    s32 unknown_00;
    s32 unknown_04;
    s32 unknown_08;
    s32 unknown_0C;
    s32 unknown_10[4];
    s32 unknown_20;
    s32 unknown_24[3];
} Config;

typedef struct Player {
    const void *methods;
    volatile s32 used;
    s32 unknown_08;
    Config config;
    s32 unknown_3C;
    s32 unknown_40;
    s32 unknown_44;
    s32 unknown_48;
    s32 unknown_4C;
    s32 unknown_50;
    s32 unknown_54;
    s32 unknown_58;
    s32 unknown_5C;
    s32 unknown_60;
    u8 unknown_64[8];
    s32 unknown_6C;
    s32 unknown_70;
    s8 unknown_74;
    s8 unknown_75;
    s8 unknown_76;
    s8 unknown_77;
    s32 unknown_78;
    u8 unknown_7C[12];
    s32 unknown_88;
    u8 unknown_8C[32];
    s32 unknown_AC;
    s32 unknown_B0;
    s32 unknown_B4;
    u8 unknown_B8[0xD8];
    s32 unknown_190;
    u8 unknown_194[0x40];
    s32 unknown_1D4;
    u8 unknown_1D8[0x1C];
    s32 unknown_1F4;
    u8 unknown_1F8[0xC0];
} Player;

typedef struct Setup {
    s32 unknown_00;
    s32 unknown_04;
    s32 unknown_08;
} Setup;

typedef struct Library {
    s32 unknown_00;
    Setup setup;
    u8 unknown_10[0x5C];
    Player players[8];
} Library;

s32 func_0016ACF8(s32);
void func_0016AE50(s32, s32);
s32 func_0016F060(s32, s32);
void func_00182CE8(Config *, s32 *, s32 *, s32 *, s32 *, s32 *, s32 *);
s32 func_001834A0(Player *, Config *);
void func_00183C20(Player *);
void func_00183DC8(Player *, Config *, s32, s32);
s32 func_00183FB8(Player *);
s32 func_00184370(Config *);
void func_001843C0(Player *, Config *);
s32 func_00184418(void);
s32 func_00184480(Player *);
void func_00184548(Player *);
void func_00185900(Player *);
void func_00185980(Player *);
Library *func_00185CF8(void);
void func_00186170(s32);
void func_00186CC0(Player *);
s32 func_00188DF8(s32, s32, s32, s32);
void func_00189470(Player *, s32);
s32 func_00189870(Player *);
s32 func_00189900(Player *);
void func_00189960(Player *);
void func_0018B740(const char *, ...);
void func_0018C378(Player *, s32);
void func_0018C388(Player *, s32);
s32 func_0018C730(s32);
s32 func_0019E3B0(s32, s32, s32 *);
void *memset(void *, s32, u32);

extern const u8 D_003DD0B0[];
extern const char D_0041CD68[], D_0041CD98[], D_0041CDC8[], D_0041CE08[], D_0041CE30[], D_0041CE58[],
    D_0041CE80[], D_0041CEA0[];

Player *func_00183FE0(Config *arg0)
{
    s32 size;
    s32 unknown_1;
    s32 unknown_2;
    s32 unknown_3;
    s32 unknown_4;
    s32 unknown_5;
    s32 i;
    Library *library;
    Setup *setup;
    Player *player;
    s32 handle;

    if (arg0 == 0) {
        func_0018B740(D_0041CD68);
        return 0;
    }
    if (func_00184418() != 1)
        return 0;
    library = func_00185CF8();
    setup = &library->setup;
    for (i = 0; i < 8; i++) {
        player = &library->players[i];
        if (player->used == 0)
            break;
    }
    if (i == 8) {
        func_00186170(-11);
        func_0018B740(D_0041CD98);
        return 0;
    }
    if (func_00184370(arg0) == -1) {
        func_0018B740(D_0041CDC8);
        return 0;
    }
    if (player != 0)
        memset(player, 0, sizeof(Player));
    func_001843C0(player, arg0);
    player->config = *arg0;
    handle = func_001834A0(player, arg0);
    player->unknown_40 = handle;
    if (handle == 0) {
        func_0018B740(D_0041CE08);
        func_00184548(player);
        return 0;
    }
    func_00183C20(player);
    func_00182CE8(arg0, &size, &unknown_1, &unknown_2, &unknown_3, &unknown_4, &unknown_5);
    func_00183DC8(player, arg0, setup->unknown_04, setup->unknown_08);
    player->unknown_1D4 = func_00183FB8(player);
    if (player->unknown_1D4 == 0) {
        func_0018B740(D_0041CE30);
        func_00184548(player);
        return 0;
    }
    player->unknown_1F4 = func_0016F060(0, 0);
    if (player->unknown_1F4 == 0) {
        func_0018B740(D_0041CE58);
        func_00184548(player);
        return 0;
    }
    player->unknown_5C = size;
    player->unknown_3C = 1;
    player->unknown_6C = 0;
    player->unknown_50 = arg0->unknown_20;
    player->unknown_08 = 0;
    player->methods = D_003DD0B0;
    player->unknown_54 = arg0->unknown_20;
    if (func_0019E3B0(handle, 3, &player->unknown_48) != 0)
        player->unknown_48 = 0;
    player->unknown_70 = 1;
    player->unknown_74 = 0;
    player->unknown_75 = 0;
    player->unknown_76 = 0;
    player->unknown_77 = 0;
    player->unknown_60 = 0;
    func_0018C378(player, 0);
    func_0018C388(player, 0);
    player->unknown_58 = 1;
    player->unknown_88 = 0;
    player->unknown_44 = func_0018C730(player->unknown_1D4);
    if (player->unknown_44 == 0) {
        func_00184548(player);
        return 0;
    }
    func_00186CC0(player);
    player->unknown_4C = func_0016ACF8(player->unknown_1D4);
    player->unknown_78 = 0;
    func_0016AE50(player->unknown_4C, player->unknown_44);
    if (func_00184480(player) == -1) {
        func_00184548(player);
        return 0;
    }
    {
        s32 temp = func_00188DF8(player->unknown_B0, player->unknown_B4, arg0->unknown_08, arg0->unknown_0C);
        if (temp == 0) {
            func_0018B740(D_0041CE80);
            func_00184548(player);
            return 0;
        }
        player->unknown_AC = temp;
    }
    func_00189470(player, player->config.unknown_20);
    player->unknown_190 = func_00189870(player);
    if (func_00189900(player) != 0) {
        func_0018B740(D_0041CEA0);
        func_00184548(player);
        return 0;
    }
    func_00189960(player);
    func_00185900(player);
    func_00185980(player);
    player->used = 1;
    return player;
}
