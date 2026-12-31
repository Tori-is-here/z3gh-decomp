#include "m2c_prelude.h"

typedef struct Request {
    u8 unknown_00[7];
    s8 level;
    u8 unknown_08[2];
    s16 player;
} Request;

typedef struct Prizes {
    u8 unknown_00[0xC];
    s8 items[10];
    s8 odds[10];
} Prizes;

typedef struct Results {
    u8 unknown_00[0x30];
    Prizes prizes;
} Results;

typedef struct Prize {
    Request *request;
} Prize;

typedef struct Scene {
    u8 unknown_00[0x40];
    Results *results;
    u8 unknown_44[0x14];
    s32 money;
    u8 unknown_5C[0x14];
    Prize prize;
} Scene;

typedef struct Stock {
    s16 count;
    s16 items[0x5DF];
} Stock;

typedef struct Save {
    u8 unknown_000[0xBC0];
    Stock stocks[4];
} Save;

extern Scene *D_00428554;
extern Save D_0057E940;
extern s8 D_00584B92[];
extern s8 D_00428558;
extern void *memset(void *, s32, u32);
extern u32 advance_pseudorandom_state(s32);

static inline s32 get_percent(Stock *stock)
{
    s32 bonuses[7] = {10, 20, 40, 60, 100, 200, 400};
    s32 percent = 100;
    s32 i;
    s32 j;

    for (i = 0; i < 7; i++) {
        for (j = 0; j < stock->count; j++) {
            if (stock->items[j] == i + 0x1BE)
                percent += bonuses[i];
        }
    }
    return percent;
}

static inline void set_items(Prizes *prizes)
{
    s32 limits[6] = {30000, 40000, 50000, 100000, 120000, 150000};
    s32 items[6][10] = {{10, 11, 12, -1, 0, 0, 0, 0, 0, 0}, {0, 1, 2, 4, 5, -1, 0, 0, 0, 0},
                        {0, 1, 2, 4, 5, 7, -1, 0, 0, 0},    {0, 1, 2, 3, 4, 5, 7, -1, 0, 0},
                        {0, 1, 2, 3, 4, 5, 6, 7, -1, 0},    {0, 1, 2, 3, 4, 5, 6, 7, 8, 9}};
    s8 odds[6][10] = {{10, 5, -1, 0, 0, 0, 0, 0, 0, 0}, {5, 5, 5, 5, -1, 0, 0, 0, 0, 0},
                      {5, 5, 5, 5, 5, -1, 0, 0, 0, 0},  {5, 5, 5, 5, 5, 5, -1, 0, 0, 0},
                      {5, 5, 5, 5, 5, 5, 5, -1, 0, 0},  {5, 5, 5, 5, 5, 5, 5, 5, 5, -1}};
    s32 k;
    s32 row;
    s32 i;
    s32 money = D_00428554->money;

    for (i = 0; i < 6; i++) {
        row = i;
        if (limits[i] >= money)
            break;
    }
    for (k = 0; k < 10; k++) {
        if (items[row][k] == -1)
            break;
        prizes->items[k] = items[row][k];
        if (k > 0 && odds[row][k - 1] != -1)
            prizes->odds[k - 1] = D_00428558 + (odds[row][k - 1] + advance_pseudorandom_state(0x20) % 10);
    }
}

/* Works out the prize money and the capsules of a won tournament. */
void func_00305CD0(void)
{
    Prizes *prizes = &D_00428554->results->prizes;

    memset(prizes->items, -1, 10);
    {
        Scene *scene = D_00428554;
        Prize *prize = &scene->prize;
        Request *request = prize->request;

        if (request != 0) {
            s32 money;
            s32 amount;
            s32 percent = get_percent(&D_0057E940.stocks[request->player]);

            amount = (D_00584B92[0] - 3) * 20000 + 10000;
            money = (f32)(amount * percent) / 100.0f;
            if (prize->request->level == D_00584B92[0])
                scene->money = money / 100 * 100;
            else if (prize->request->level == D_00584B92[0] - 1)
                scene->money = money / 2 / 100 * 100;
            else
                scene->money = 0;
        } else {
            scene->money = 0;
        }
    }
    set_items(prizes);
}
