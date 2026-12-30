#include "m2c_prelude.h"

extern s8 D_00421960[2][17][2];
extern u32 advance_pseudorandom_state(s32);
s32 func_0021AD00(s32 level, s32 variant)
{
    s8 *choices;
    s8 *choice;
    s32 count;
    s32 result;
    s8 (*row)[2];

    level = level > 16 ? 16 : level < 0 ? 0 : level;
    variant = variant != 0;
    count = 0;
    choices = (s8 *)((s32)D_00421960[variant] + level * 2);
    choice = choices;
    while (count < 4 && *choice >= 0) {
        choice++;
        count++;
    }
    if (count <= 0)
        result = -1;
    else if (count == 1)
        result = *choices;
    else
        result = choices[advance_pseudorandom_state(0x20) % count];
    return result;
}
