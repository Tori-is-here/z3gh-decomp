#include "m2c_prelude.h"

typedef struct Entry { s8 unknown_0[4]; s8 state; s8 unknown_5[2]; s8 round; s8 unknown_8[2]; s16 character; s8 unknown_C[8]; } Entry;
typedef struct Board { u8 unknown_000[0x70]; Entry *current; u8 unknown_074[0x278]; Entry entries[32]; } Board;
extern Board *D_00428554;
extern s8 D_00584B90[], D_00584B91[], D_00584B92[], D_0046A5CB[];
s32 func_003089C0(s32 select)
{
    s32 i;
    s32 j;
    s32 k;

    if (select) {
        *D_00584B91 = -1;
        *D_00584B90 = -1;
    }
    for (i = 0; i < 1 << *D_00584B92; i++) {
        Entry *entry = &D_00428554->entries[i];
        if (entry->character < 0)
            continue;
        if ((u32)(entry->state - 1) >= 2)
            continue;
        if (entry->round == *D_00584B92)
            return 5;
        if (entry->round != *D_0046A5CB)
            continue;
        if ((i >> entry->round) & 1) {
            s32 start = ((i - (1 << entry->round)) >> entry->round) << entry->round;
            for (k = start; k < start + (1 << entry->round); k++) {
                if (D_00428554->entries[k].round == entry->round && select) {
                    *D_00584B90 = k;
                    *D_00584B91 = i;
                }
            }
        } else {
            s32 start = ((i + (1 << entry->round)) >> entry->round) << entry->round;
            for (j = start; j < start + (1 << entry->round); j++) {
                if (D_00428554->entries[j].round == entry->round && select) {
                    *D_00584B90 = i;
                    *D_00584B91 = j;
                }
            }
        }
        if (select && *D_00584B90 == -1 && *D_00584B91 == -1) {
            D_00428554->current = entry;
            return 4;
        }
        return 3;
    }
    return 5;
}
