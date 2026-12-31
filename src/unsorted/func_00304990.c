#include "m2c_prelude.h"

typedef struct Entry {
    u8 unknown_00[7];
    s8 round;
    s16 character;
    s16 player;
    u8 unknown_0C[8];
} Entry;

typedef struct Board {
    u8 unknown_000[0x5C];
    s16 lines;
    u8 unknown_05E[0xA];
    s32 is_new_round;
    u8 unknown_06C[0x280];
    Entry entries[32];
} Board;

typedef struct Line {
    s32 number;
    s32 unknown_04;
    s32 order;
} Line;

typedef struct Task {
    u8 unknown_00[0x30];
    Line line;
} Task;

extern Board *D_00428554;
extern s8 D_0046A5CB[];

typedef struct Settings {
    s8 players;
    u8 unknown_0001[0x624F];
    s8 cursors[2];
} Settings;

extern Settings D_0057E940;
extern s8 D_00584B91[], D_00584B92[];
extern s16 D_00411CF0[];
extern s16 D_00411D40[][4];
extern const char D_00427310[];
extern u32 advance_pseudorandom_state(s32);
extern void func_003048D0(void *);
extern void *memset(void *, s32, u32);
extern Task *register_tcb(void *, void *, s32, s32, s32, const char *);

/* Queues a line of the commentator. */
static inline void say(s32 number)
{
    Line *line = &register_tcb(func_003048D0, NULL, 0x3000, 0x200, 0x2000, D_00427310)->line;

    memset(line, 0, sizeof(Line));
    line->number = number;
    line->order = D_00428554->lines;
    D_00428554->lines++;
}

/* 1 when a player has won, 2 when both players have come equally far, otherwise 0. */
static inline s32 get_outcome(Entry **entries, s32 *players, s32 *winner)
{
    s32 outcome = 0;

    if (players[0] >= 0 && players[1] >= 0) {
        if (entries[0]->round > entries[1]->round) {
            *winner = entries[0]->character;
            outcome = 1;
        } else if (entries[0]->round == entries[1]->round) {
            outcome = 2;
        } else {
            *winner = entries[1]->character;
            outcome = 1;
        }
    } else if (players[0] >= 0) {
        if (entries[0]->round > entries[1]->round) {
            *winner = entries[0]->character;
            outcome = 1;
        } else if (entries[0]->round == entries[1]->round) {
            outcome = 2;
        }
    } else {
        if (entries[1]->round > entries[0]->round) {
            *winner = entries[1]->character;
            outcome = 1;
        } else if (entries[1]->round == entries[0]->round) {
            outcome = 2;
        }
    }
    return outcome;
}

/* The commentator of the tournament: picks the lines for a situation. */
void func_00304990(s32 situation)
{
    s32 characters[2];
    Entry *entries[2];
    s32 players[2];
    s32 round = D_0046A5CB[0];
    s32 winner;
    s32 outcome;
    s32 i;

    for (i = 0; i < 2; i++) {
        entries[i] = &D_00428554->entries[D_0057E940.cursors[i]];
        characters[i] = entries[i]->character;
        players[i] = entries[i]->player;
    }
    outcome = get_outcome(entries, players, &winner);
    switch (situation) {
    case 0:
        say(D_00411D40[0][0]);
        say(D_00411D40[0][1]);
        break;
    case 1:
    case 2:
    case 3: {
        s32 first = D_00411CF0[characters[0]];
        s32 second = D_00411CF0[characters[1]] + 1;

        if (round + 1 == D_00584B92[0]) {
            say(D_00411D40[3][0]);
            say(D_00411D40[8][advance_pseudorandom_state(32) % 3]);
            say(first);
            say(second);
            say(D_00411D40[10][0]);
        } else if (round + 2 == D_00584B92[0]) {
            if (D_00428554->is_new_round) {
                say(D_00411D40[2][advance_pseudorandom_state(32) % 3]);
                say(D_00411D40[7][advance_pseudorandom_state(32) % 2]);
            }
            say(first);
            say(second);
            say(D_00411D40[9][advance_pseudorandom_state(32) % 3]);
        } else if (round > 0) {
            if (D_00428554->is_new_round) {
                say(D_00411D40[2][advance_pseudorandom_state(32) % 3]);
                say(D_00411D40[4 + round][advance_pseudorandom_state(32) % 2]);
            }
            say(first);
            say(second);
            say(D_00411D40[9][advance_pseudorandom_state(32) % 3]);
        } else {
            if (D_00428554->is_new_round) {
                say(D_00411D40[1][0]);
                say(D_00411D40[4][advance_pseudorandom_state(32) % 2]);
            }
            say(first);
            say(second);
            say(D_00411D40[9][advance_pseudorandom_state(32) % 3]);
        }
        break;
    }
    case 11:
        switch (outcome) {
        case 0:
            say(D_00411D40[12][advance_pseudorandom_state(32) % 2]);
            say(D_00411D40[12][2]);
            break;
        case 1: {
            s32 name = D_00411CF0[winner] + 1;

            say(D_00411D40[11][0]);
            say(name);
            break;
        }
        case 2:
            say(D_00411D40[13][0]);
            break;
        }
        break;
    case 14:
        say(D_00411D40[14][1]);
        say(D_00411D40[17][0]);
        break;
    case 15:
        say(D_00411D40[15][0]);
        if (D_0057E940.players == 1)
            say(D_00411D40[15][1]);
        say(D_00411D40[15][2]);
        say(D_00411D40[17][0]);
        break;
    case 16:
        say(D_00411D40[16][0]);
        if (D_0057E940.players == 1)
            say(D_00411D40[16][1]);
        say(D_00411D40[16][2]);
        say(D_00411D40[17][0]);
        break;
    case 17:
        say(D_00411D40[17][0]);
        break;
    }
}
