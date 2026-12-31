#include "m2c_prelude.h"
/* Moves one bit of a byte to another place. */
#define BIT(value, from, to) (((u64)(value) >> (from) & 1) << (to))

/* Unpacks the 27 bytes that func_00302590 packs: a character, a level, seven stats and seven items. Fails
 * when one of the two inverted copies of the seed, the parity or one of the values is wrong. */
s32 func_003007E0(s16 *fields, u8 *in)
{
    s16 items[7];
    s16 character;
    s16 packed_level;
    s16 stat0, stat1, stat2, stat3, stat4, stat5, stat6;
    s16 level;
    u64 seed;
    u64 seed_copy;
    u64 other_copy;
    s64 count;
    s64 i;

    seed = (u64)in[3] | (((u64)in[2] << 8 & 0xFF00ULL) |
                         (((u64)in[0] << 24 & 0xFF000000ULL) | ((u64)in[1] << 16 & 0xFF0000ULL)));
    seed_copy = 0;
    other_copy = 0;
    character = BIT(in[4], 7, 5) | BIT(in[4], 5, 4) | BIT(in[4], 3, 3) | BIT(in[4], 1, 2) | BIT(in[5], 7, 1) |
                BIT(in[5], 5, 0);
    seed_copy |=
        BIT(in[4], 6, 31) | BIT(in[4], 4, 30) | BIT(in[4], 2, 29) | BIT(in[4], 0, 28) | BIT(in[5], 6, 27);
    packed_level = BIT(in[5], 4, 7) | BIT(in[5], 2, 6) | BIT(in[5], 1, 5) | BIT(in[6], 7, 4) |
                   BIT(in[6], 6, 3) | BIT(in[6], 4, 2) | BIT(in[6], 3, 1) | BIT(in[6], 1, 0);
    seed_copy |=
        BIT(in[5], 3, 26) | BIT(in[5], 0, 25) | BIT(in[6], 5, 24) | BIT(in[6], 2, 23) | BIT(in[6], 0, 22);
    stat0 = BIT(in[7], 6, 4) | BIT(in[7], 5, 3) | BIT(in[7], 3, 2) | BIT(in[7], 2, 1) | BIT(in[7], 0, 0);
    seed_copy |= BIT(in[7], 7, 21) | BIT(in[7], 4, 20) | BIT(in[7], 1, 19);
    stat1 = BIT(in[8], 7, 4) | BIT(in[8], 6, 3) | BIT(in[8], 4, 2) | BIT(in[8], 2, 1) | BIT(in[8], 1, 0);
    seed_copy |= BIT(in[8], 5, 18) | BIT(in[8], 3, 17) | BIT(in[8], 0, 16);
    stat2 = BIT(in[9], 7, 4) | BIT(in[9], 4, 3) | BIT(in[9], 3, 2) | BIT(in[9], 1, 1) | BIT(in[9], 0, 0);
    seed_copy |= BIT(in[9], 6, 15) | BIT(in[9], 5, 14) | BIT(in[9], 2, 13);
    stat3 = BIT(in[10], 6, 4) | BIT(in[10], 5, 3) | BIT(in[10], 3, 2) | BIT(in[10], 2, 1) | BIT(in[10], 0, 0);
    seed_copy |= BIT(in[10], 7, 12) | BIT(in[10], 4, 11) | BIT(in[10], 1, 10);
    stat4 = BIT(in[11], 7, 4) | BIT(in[11], 5, 3) | BIT(in[11], 4, 2) | BIT(in[11], 2, 1) | BIT(in[11], 1, 0);
    seed_copy |= BIT(in[11], 6, 9) | BIT(in[11], 3, 8) | BIT(in[11], 0, 7);
    stat5 = BIT(in[12], 6, 4) | BIT(in[12], 4, 3) | BIT(in[12], 3, 2) | BIT(in[12], 1, 1) | BIT(in[12], 0, 0);
    seed_copy |= BIT(in[12], 7, 6) | BIT(in[12], 5, 5) | BIT(in[12], 2, 4);
    stat6 = BIT(in[13], 6, 4) | BIT(in[13], 5, 3) | BIT(in[13], 3, 2) | BIT(in[13], 2, 1) | BIT(in[13], 0, 0);
    seed_copy |= BIT(in[13], 7, 3) | BIT(in[13], 4, 2) | BIT(in[13], 1, 1);
    items[0] = BIT(in[14], 7, 9) | BIT(in[14], 6, 8) | BIT(in[14], 4, 7) | BIT(in[14], 3, 6) |
               BIT(in[14], 1, 5) | BIT(in[14], 0, 4) | BIT(in[15], 6, 3) | BIT(in[15], 5, 2) |
               BIT(in[15], 3, 1) | BIT(in[15], 2, 0);
    seed_copy |= BIT(in[14], 5, 0);
    other_copy |= BIT(in[14], 2, 31) | BIT(in[15], 7, 30) | BIT(in[15], 4, 29);
    items[1] = BIT(in[15], 0, 9) | BIT(in[16], 7, 8) | BIT(in[16], 5, 7) | BIT(in[16], 4, 6) |
               BIT(in[16], 3, 5) | BIT(in[16], 1, 4) | BIT(in[16], 0, 3) | BIT(in[17], 7, 2) |
               BIT(in[17], 5, 1) | BIT(in[17], 4, 0);
    other_copy |= BIT(in[15], 1, 28) | BIT(in[16], 6, 27) | BIT(in[16], 2, 26) | BIT(in[17], 6, 25);
    items[2] = BIT(in[17], 3, 9) | BIT(in[17], 1, 8) | BIT(in[17], 0, 7) | BIT(in[18], 7, 6) |
               BIT(in[18], 5, 5) | BIT(in[18], 4, 4) | BIT(in[18], 3, 3) | BIT(in[18], 1, 2) |
               BIT(in[18], 0, 1) | BIT(in[19], 7, 0);
    other_copy |= BIT(in[17], 2, 24) | BIT(in[18], 6, 23) | BIT(in[18], 2, 22) | BIT(in[19], 6, 21);
    items[3] = BIT(in[19], 5, 9) | BIT(in[19], 4, 8) | BIT(in[19], 3, 7) | BIT(in[19], 1, 6) |
               BIT(in[19], 0, 5) | BIT(in[20], 6, 4) | BIT(in[20], 5, 3) | BIT(in[20], 3, 2) |
               BIT(in[20], 2, 1) | BIT(in[20], 0, 0);
    other_copy |= BIT(in[19], 2, 20) | BIT(in[20], 7, 19) | BIT(in[20], 4, 18) | BIT(in[20], 1, 17);
    items[4] = BIT(in[21], 7, 9) | BIT(in[21], 6, 8) | BIT(in[21], 4, 7) | BIT(in[21], 3, 6) |
               BIT(in[21], 1, 5) | BIT(in[21], 0, 4) | BIT(in[22], 6, 3) | BIT(in[22], 5, 2) |
               BIT(in[22], 3, 1) | BIT(in[22], 2, 0);
    other_copy |= BIT(in[21], 5, 16) | BIT(in[21], 2, 15) | BIT(in[22], 7, 14) | BIT(in[22], 4, 13);
    items[5] = BIT(in[22], 0, 9) | BIT(in[23], 7, 8) | BIT(in[23], 5, 7) | BIT(in[23], 4, 6) |
               BIT(in[23], 3, 5) | BIT(in[23], 1, 4) | BIT(in[23], 0, 3) | BIT(in[24], 7, 2) |
               BIT(in[24], 5, 1) | BIT(in[24], 4, 0);
    other_copy |= BIT(in[22], 1, 12) | BIT(in[23], 6, 11) | BIT(in[23], 2, 10) | BIT(in[24], 6, 9);
    items[6] = BIT(in[24], 2, 9) | BIT(in[24], 1, 8) | BIT(in[25], 7, 7) | BIT(in[25], 6, 6) |
               BIT(in[25], 4, 5) | BIT(in[25], 3, 4) | BIT(in[25], 2, 3) | BIT(in[25], 0, 2) |
               BIT(in[26], 7, 1) | BIT(in[26], 6, 0);
    other_copy |= BIT(in[24], 3, 8) | BIT(in[24], 0, 7) | BIT(in[25], 5, 6) | BIT(in[25], 1, 5) |
                  BIT(in[26], 5, 4) | BIT(in[26], 4, 3) | BIT(in[26], 3, 2) | BIT(in[26], 2, 1) |
                  BIT(in[26], 1, 0);
    seed_copy = ~seed_copy & 0xFFFFFFFF;
    other_copy = ~other_copy & 0xFFFFFFFF;
    if (seed != seed_copy)
        return -1;
    if (seed != other_copy)
        return -1;
    count = 0;
    for (i = 0; i < 27; i++) {
        u8 value = in[(s32)i];

        count += value & 1;
        count += value >> 1 & 1;
        count += value >> 2 & 1;
        count += value >> 3 & 1;
        count += value >> 4 & 1;
        count += value >> 5 & 1;
        count += value >> 6 & 1;
        count += value >> 7 & 1;
    }
    if (count & 1)
        return -1;
    stat0 -= 7;
    stat2 -= 7;
    stat3 -= 7;
    stat4 -= 7;
    stat5 -= 7;
    stat6 -= 7;
    items[0] -= 300;
    items[1] -= 300;
    items[2] -= 300;
    items[3] -= 300;
    items[4] -= 300;
    items[5] -= 300;
    items[6] -= 300;
    level = packed_level - 7;
    if (level != stat0 + stat1 + stat2 + stat3 + stat4 + stat5 + stat6)
        return -1;
    for (i = 0; i < 7; i++) {
        if (items[(s32)i] != 0x3FF && items[(s32)i] > 0x254)
            return -1;
    }
    fields[0] = character - 7;
    fields[1] = 0;
    fields[2] = level > 99 ? 99 : level;
    fields[3] = stat0;
    fields[4] = stat1;
    fields[5] = stat2;
    fields[6] = stat3;
    fields[7] = stat4;
    fields[8] = stat5;
    fields[9] = stat6;
    fields[10] = items[0];
    fields[11] = items[1];
    fields[12] = items[2];
    fields[13] = items[3];
    fields[14] = items[4];
    fields[15] = items[5];
    fields[16] = items[6];
    return 0;
}
