#include "m2c_prelude.h"

typedef struct Slots {
    s32 count;
    s32 items[4];
    u8 unknown_14[12];
} Slots;

typedef struct Player {
    s32 unknown_00;
    u8 unknown_04[0x8DE];

    struct {
        s16 rows[38][7];
        s16 unknown;
    } sets[2];

    u8 unknown_D0E[0xC74F];
    u8 counts[0x263];
} Player;

typedef struct Work {
    u8 unknown_00[0x5C];
    Slots slots[2];
    u8 unknown_9C[0x1E4];
    Player players[2];
} Work;

typedef struct Row {
    s32 count;
    s32 items[7];
} Row;

extern Work *D_004283AC;
extern void func_00272000(Row *, s32);
extern void func_0027B930(Row *, s32);

/* Uses up the capsules in the slots of a player and takes the missing ones out of the saved sets. */
void func_0027BA20(s32 side, s32 mark)
{
    s32 item;
    s32 j;
    s32 other;
    s32 k;
    s32 count;
    s32 m;
    s32 n;
    s32 i;
    s32 l;
    Player *player = &D_004283AC->players[side];
    for (i = 0; i < 4; i++) {
        if (i == D_004283AC->slots[side].count)
            break;
        item = D_004283AC->slots[side].items[i];
        if (item <= 0)
            break;
        player->counts[item]--;
        if (player->counts[item] < 0)
            player->counts[item] = 0;
        for (j = 0; j < 2; j++)
            for (k = 0; k < 38; k++) {
                count = 0;
                for (m = 0; m < 7; m++)
                    if (player->sets[j].rows[k][m] == item)
                        count++;
                if (count > player->counts[item]) {
                    Row row;
                    count = 0;
                    for (l = 0; l < 7; l++) {
                        row.items[l] = player->sets[j].rows[k][l];
                        if (row.items[l] > 0)
                            count++;
                    }
                    row.count = count;
                    func_00272000(&row, 240);
                    func_0027B930(&row, item);
                    for (l = 0; l < 7; l++)
                        player->sets[j].rows[k][l] = row.items[l];
                }
            }
    }
    if (mark != 0) {
        for (n = 0; n < 4; n++) {
            other = 1;
            if (D_004283AC->slots[side ^ other].items[n] == -1)
                break;
            player->counts[D_004283AC->slots[side ^ other].items[n]] = 1;
        }
        return;
    }
}
