#include "m2c_prelude.h"

typedef struct Entry {
    u8 unknown_00[4];
    s8 round;
    u8 unknown_05[2];
    s8 score;
    u8 unknown_08[2];
    s16 id;
    u8 unknown_0C[8];
} Entry;

typedef struct Work {
    u8 unknown_000[0x70];
    Entry *winner;
    u8 unknown_074[0x278];
    Entry entries[32];
} Work;

extern Work *D_00428554;
extern s8 D_00584B90[], D_00584B91[], D_00584B92[];

/* Works out if a tournament goes on, is won, or is over. */
s32 func_00308140(void)
{
    u32 rounds = D_00584B92[0];
    s32 is_over = 1;
    Entry *winner = NULL;
    s32 best;
    s32 i;
    s32 j;

    for (i = 0; i < 1 << (s32)rounds; i++) {
        Entry *entry = &D_00428554->entries[i];

        if (entry->id >= 0 && (u32)(entry->round - 1) < 2) {
            is_over = 0;
            break;
        }
    }
    best = 0;
    for (j = 0; j < 1 << (s32)rounds; j++) {
        Entry *entry = &D_00428554->entries[j];

        if (entry->id >= 0 && entry->score > best) {
            best = entry->score;
            winner = entry;
        }
    }
    if (is_over) {
        if (best == rounds - 1) {
            D_00428554->winner = winner;
            return 1;
        }
        return 0;
    }
    if (best == rounds) {
        D_00428554->winner = winner;
        return 2;
    }
    if (D_00584B90[0] == -1 && D_00584B91[0] == -1)
        return 4;
    return 3;
}
