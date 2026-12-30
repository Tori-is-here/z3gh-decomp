#include "m2c_prelude.h"

extern u32 advance_pseudorandom_state(s32);
extern s16 D_00422B80[];

/* Picks one of the entries whose bit is set in choices, at random. */
s16 func_00308BA0(u64 choices)
{
    u32 count = 0;
    s32 selected;
    s32 i;
    u64 mask = choices;

    for (; choices != 0; choices >>= 1) {
        if (choices & 1)
            count++;
    }
    if (count == 0)
        return 0;
    selected = advance_pseudorandom_state(32) % count;
    for (i = 0; i <= selected; i++) {
        if (!(mask & ((u64)1 << i)))
            selected++;
    }
    return D_00422B80[selected];
}
