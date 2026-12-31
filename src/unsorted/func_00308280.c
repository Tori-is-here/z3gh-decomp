#include "m2c_prelude.h"

typedef struct Entry {
    s32 time;
    s8 state;
    u8 unknown_05[2];
    s8 wins;
    s16 unknown_08, player;
    u8 unknown_0C[8];
} Entry;

typedef struct Board {
    u8 unknown_000[0x64];
    s16 winner, loser;
    u8 unknown_068[0x284];
    Entry entries[32];
} Board;

extern Board *D_00428554;
extern s8 D_0057E940[];
extern u8 D_00584B90[], D_00584B91[];

static inline void set_winner(s32 index)
{
    Entry *entry = &D_00428554->entries[index];

    entry->wins++;
    D_00428554->winner = index;
}

static inline void remove_entry(s32 index)
{
    Entry *entry = &D_00428554->entries[index];

    entry->state = 3;
    entry->time = 0;
}

static inline void set_loser(s32 index)
{
    remove_entry(index);
    D_00428554->loser = index;
}

void func_00308280(s32 result)
{
    s32 first = *(s8 *)D_00584B90;
    s32 second = *(s8 *)D_00584B91;
    s16 *players = &D_00428554->entries[0].player;
    s32 first_player = players[first * 10];
    s32 second_player = players[second * 10];

    switch (result) {
    case -1:
        if (D_0057E940[0] == 1) {
            if (first_player >= 0) {
                set_winner(first);
                set_loser(second);
            } else {
                set_winner(second);
                set_loser(first);
            }
        } else if (D_0057E940[0] == 2) {
            if (first_player >= 0 && second_player >= 0) {
                set_winner(first);
                set_loser(second);
            } else if (first_player >= 0) {
                set_winner(first);
                set_loser(second);
            } else {
                set_winner(second);
                set_loser(first);
            }
        } else if (first_player >= 0 && second_player >= 0) {
            set_winner(first);
            set_loser(second);
        } else if (first_player >= 0) {
            set_winner(first);
            set_loser(second);
        } else {
            set_loser(first);
            set_winner(second);
        }
        break;
    case 1:
        if (D_0057E940[0] == 1) {
            if (first_player >= 0) {
                set_loser(first);
                set_winner(second);
            } else {
                set_loser(second);
                set_winner(first);
            }
        } else if (D_0057E940[0] == 2) {
            if (first_player >= 0 && second_player >= 0) {
                set_loser(first);
                set_winner(second);
            } else if (first_player >= 0) {
                set_loser(first);
                set_winner(second);
            } else {
                set_loser(second);
                set_winner(first);
            }
        } else if (first_player >= 0 && second_player >= 0) {
            set_loser(first);
            set_winner(second);
        } else if (first_player >= 0) {
            set_loser(first);
            set_winner(second);
        } else {
            set_winner(first);
            set_loser(second);
        }
        break;
    case 0:
        remove_entry(first);
        remove_entry(second);
        D_00428554->loser = first;
        D_00428554->winner = -1;
        break;
    }
}
