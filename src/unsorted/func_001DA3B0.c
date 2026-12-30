#include "m2c_prelude.h"

extern u8 *D_00428160;
extern void set_character_pair_link(void *, void *);
void func_001DA3B0(void)
{
    s32 i;
    u8 *battle;
    u8 *fighter;
    i = 0;
    battle = D_00428160;
    fighter = battle + 0x830;
    while (i < *(s32 *)(battle + 0x8918)) {
        set_character_pair_link(fighter, 0);
        i++;
        fighter += 0x2030;
    }
}
