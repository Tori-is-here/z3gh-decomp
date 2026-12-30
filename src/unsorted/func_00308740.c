#include "m2c_prelude.h"

typedef struct Entrant {
    u8 unknown_00[4];
    s8 result;
    u8 unknown_05[2];
    s8 round;
    u8 unknown_08[2];
    s16 player;
    u8 unknown_0C[8];
} Entrant;
typedef struct Tournament {
    u8 unknown_000[0x2EC];
    Entrant entrants[1];
} Tournament;
extern Tournament *D_00428554;
extern s8 D_0046A5CB[];
extern s8 D_00584B92[];
extern u32 advance_pseudorandom_state(s32);

/* Settles the computer's matches of the current round. */
static inline void settle_match(Entrant *entrant, s32 start)
{
    s32 round = entrant->round;
    s32 i;

    for (i = start; i < start + (1 << round); i++) {
        if (D_00428554->entrants[i].round == round) {
            if (advance_pseudorandom_state(32) & 1) {
                D_00428554->entrants[i].result = 5;
                entrant->round++;
            } else {
                D_00428554->entrants[i].round++;
                entrant->result = 5;
            }
            break;
        }
    }
    if (start + (u32)(1 << entrant->round) == i)
        entrant->round++;
}

void func_00308740(void)
{
    s32 i;

    for (i = 0; i < 1 << D_00584B92[0]; i++) {
        Entrant *entrant = &D_00428554->entrants[i];

        if (entrant->player == -1 && entrant->result == 1 && entrant->round == D_0046A5CB[0]) {
            s32 round = entrant->round;

            if ((i >> round) & 1)
                settle_match(entrant, ((i - (1 << round)) >> round) << round);
            else
                settle_match(entrant, ((i + (1 << round)) >> round) << round);
        }
    }
}
