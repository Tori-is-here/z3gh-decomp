#include "common.h"

typedef struct Table {
    s32 words[17];
} Table __attribute__((aligned(4)));

typedef struct Config {
    s32 unknown_00;
    void *work;
    s32 unknown_08;
    s32 unknown_0C;
    s32 unknown_10;
    s32 unknown_14[5];
    s32 unknown_28;
    s32 unknown_2C;
    s32 unknown_30;
    s32 unknown_34;
    s32 unknown_38;
    void *unknown_3C;
    s32 unknown_40;
} Config;

typedef struct Source {
    s32 type;
    s32 unknown_04;
    s32 unknown_08;
    s32 unknown_0C;
    s32 unknown_10;
    s32 unknown_14[4];
    s32 unknown_24;
} Source;

typedef struct Player {
    u8 pad_000[0x1B8];
    void *unknown_1B8;
    s32 unknown_1BC;
    u8 pad_1C0[0x18];
    s32 unknown_1D8;
    s32 unknown_1DC;
    s32 unknown_1E0;
} Player;

typedef struct Video {
    void *unknown_00;
    s32 unknown_04;
    s32 unknown_08;
    s32 unknown_0C;
    void *unknown_10;
    s32 unknown_14;
    s32 unknown_18;
    s32 unknown_1C;
    void *unknown_20;
} Video;

typedef struct Audio {
    volatile s32 unknown_00;
    s32 unknown_04;
    void *unknown_08;
    volatile s32 unknown_0C[3];
    s32 unknown_18;
    s32 unknown_1C;
} Audio;

typedef struct First {
    s32 words[4];
} First;

typedef struct Second {
    s32 words[16];
} Second;

extern s32 D_0043CD90;
extern s32 D_0043CD94;
extern s32 D_0043CD98;
extern s32 D_0043CD9C;
extern s32 D_0043CDA0;
extern s32 D_0043CDA4;
extern s32 D_0043CDA8;
extern s32 D_0043CDAC;
extern s32 D_0043CDB0;
extern Config D_003DD0F8;
extern Config D_003DD140;
extern Config D_003DD188;
extern Video D_003DD1D0;
extern Audio D_003DD1F8;
extern s32 D_003DD214;
extern const char D_0041CB70[];
extern const char D_0041CB90[];
extern const char D_0041CBB0[];
extern const char D_0041CBE0[];

void func_00182CE8(Source *, s32 *, s32 *, s32 *, s32 *, s32 *, s32 *);
void func_00182E20(Source *, s32 *, s32 *);
void func_00182F70(Source *, s32 *, s32 *);
s32 func_00182F90(void);
void *func_00184938(Player *, s32);
s32 func_00183228(Player *, Source *, First *);
s32 func_00183338(Player *, Source *, Second *);
s32 func_00183BB8(s32);
void func_0018B740(const char *, ...);
void func_00184AD8(Player *);
void func_00182DD0(Source *, s32 *, s32 *, s32 *, s32 *);
s32 func_00182F20(s32);
void func_00193E88(Video *, First *, Second *);
void func_0018CA88(Audio *);
void func_00199EB0(s32);
void *func_0019BE80(Config *, s32);
s32 func_00186170(s32);
s32 func_00191E08(void *, void (*)(void), Player *);
void func_00183BF0(Player *, void *, s32, s32);
void func_00186288(void);

void *func_001834A0(Player *player, Source *source)
{
    Config config;
    First first;
    Second second;
    s32 size_0, size_1, width, height, unknown_0, unknown_1;
    s32 type = source->type;
    void *work_0;
    void *work_4;
    s32 unknown_10 = source->unknown_10;
    s32 unknown_08 = source->unknown_08;
    s32 unknown_0C = source->unknown_0C;
    void *work_5;
    s32 extra;
    void *work_7;
    void *work_1, *work_2, *work_3, *work_6;
    s32 error_0, error_1;
    s32 value;
    void *handle;

    func_00182CE8(source, &D_0043CD94, &D_0043CD98, &D_0043CD9C, &D_0043CDA0, &D_0043CDB0, &D_0043CDAC);
    func_00182E20(source, &D_0043CDA4, &D_0043CDA8);
    func_00182F70(source, &size_0, &size_1);
    extra = func_00182F90();
    work_0 = func_00184938(player, D_0043CD98 + D_0043CD9C + D_0043CDA0 + 64);
    work_1 = func_00184938(player, D_0043CD94 + 64);
    error_0 = func_00183228(player, source, &first);
    error_1 = func_00183338(player, source, &second);
    if (func_00183BB8(type) == 1) {
        work_2 = func_00184938(player, D_0043CDB0);
        work_3 = func_00184938(player, D_0043CDAC);
    } else {
        work_2 = 0;
        work_3 = 0;
    }
    work_4 = func_00184938(player, 2048);
    work_5 = func_00184938(player, size_0);
    work_6 = func_00184938(player, size_1);
    work_7 = func_00184938(player, extra);
    if (work_0 == 0 || work_1 == 0 || error_0 != 0 || error_1 != 0 || work_4 == 0 || work_5 == 0 ||
        work_7 == 0 || work_6 == 0) {
        func_0018B740(D_0041CB70);
        func_00184AD8(player);
        return 0;
    }
    if (func_00183BB8(type) == 1 && (work_2 == 0 || work_3 == 0)) {
        func_0018B740(D_0041CB90);
        func_00184AD8(player);
        return 0;
    }
    D_0043CD90 = ((s32)work_1 + 63) & ~63;
    func_00182DD0(source, &width, &height, &unknown_0, &unknown_1);
    D_003DD1D0.unknown_08 = width;
    D_003DD1D0.unknown_00 = unknown_0;
    D_003DD1D0.unknown_04 = unknown_1;
    D_003DD1D0.unknown_0C = height;
    D_003DD1D0.unknown_10 = 0;
    D_003DD1D0.unknown_14 = width;
    D_003DD1D0.unknown_18 = height;
    D_003DD1D0.unknown_1C = unknown_10;
    D_003DD1D0.unknown_20 = 0;
    D_003DD1F8.unknown_08 = work_2;
    D_003DD1F8.unknown_18 = work_3;
    switch (type) {
    case 1:
        config = D_003DD0F8;
        player->unknown_1D8 = D_0043CD90;
        player->unknown_1DC = D_0043CD94 - D_003DD214;
        player->unknown_1E0 = D_003DD214;
        break;
    case 2:
        config = D_003DD140;
        player->unknown_1D8 = D_0043CD90;
        player->unknown_1DC = D_0043CD94 - 2048;
        player->unknown_1E0 = 2048;
        break;
    case 3:
        config = D_003DD188;
        player->unknown_1D8 = D_0043CD90;
        player->unknown_1DC = D_0043CD94 - D_003DD214;
        player->unknown_1E0 = D_003DD214;
        break;
    }
    config.unknown_28 = D_003DD214;
    if (D_0043CD98 != 0) {
        D_0043CD98 -= D_0043CD98 % config.unknown_28;
    }
    value = func_00182F20(source->unknown_24);
    config.work = work_0;
    config.unknown_08 = D_0043CD98;
    config.unknown_0C = D_0043CD9C;
    config.unknown_10 = D_0043CDA0;
    config.unknown_2C = unknown_10;
    config.unknown_30 = unknown_08;
    config.unknown_34 = unknown_0C;
    config.unknown_38 = value;
    config.unknown_3C = work_5;
    config.unknown_40 = size_0;
    func_00193E88(&D_003DD1D0, &first, &second);
    if (type == 1) {
        func_0018CA88(&D_003DD1F8);
    }
    func_00199EB0(1);
    handle = func_0019BE80(&config, 0);
    if (handle == 0) {
        func_00186170(-305);
        func_0018B740(D_0041CBB0);
        return 0;
    }
    if (func_00191E08(handle, func_00186288, player) != 0) {
        func_00186170(-303);
        func_0018B740(D_0041CBE0);
        return 0;
    }
    player->unknown_1B8 = work_7;
    player->unknown_1BC = extra;
    func_00183BF0(player, work_4, 2048, 64);
    return handle;
}
