#include "m2c_prelude.h"

extern s8 D_004219B0[3][5][2];
extern u32 advance_pseudorandom_state(s32);
s32 func_0021AC00(s32 level, s32 variant)
{
    s8 *choices;
    s8 *choice;
    s32 count;
    s32 result;

    level = level > 2 ? 2 : level < 0 ? 0 : level;
    variant = variant > 4 ? 4 : variant < 0 ? 0 : variant;
    count = 0;
    choices = (s8 *)((s32)D_004219B0[level] + variant * 2);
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
