#include "m2c_prelude.h"
/* Moves one bit of a value to another place. */
#define BIT(value, from, to) (((value) >> (from) & 1) << (to))

/* Packs the fields of a record into 27 bytes, mixed with the inverted bits of a seed. The last bit makes the
 * number of set bits even. */
void func_00302590(s16 *fields, u64 seed, u8 *out)
{
    s64 key = ~seed;
    s64 count;
    s64 i;

    out[0] = seed >> 24;
    out[1] = seed >> 16;
    out[2] = seed >> 8;
    out[3] = seed;
    out[4] = (BIT(fields[0], 5, 7) | BIT(fields[0], 4, 5) | BIT(fields[0], 3, 3) | BIT(fields[0], 2, 1)) |
             BIT(key, 31, 6) | BIT(key, 30, 4) | BIT(key, 29, 2) | BIT(key, 28, 0);
    out[5] = (BIT(fields[0], 1, 7) | BIT(fields[0], 0, 5)) | BIT(key, 27, 6);
    out[5] |= (u8)((BIT(fields[2], 7, 4) | BIT(fields[2], 6, 2) | BIT(fields[2], 5, 1)) | BIT(key, 26, 3) |
                   BIT(key, 25, 0));
    out[6] = (BIT(fields[2], 4, 7) | BIT(fields[2], 3, 6) | BIT(fields[2], 2, 4) | BIT(fields[2], 1, 3) |
              BIT(fields[2], 0, 1)) |
             BIT(key, 24, 5) | BIT(key, 23, 2) | BIT(key, 22, 0);
    out[7] = (BIT(fields[3], 4, 6) | BIT(fields[3], 3, 5) | BIT(fields[3], 2, 3) | BIT(fields[3], 1, 2) |
              BIT(fields[3], 0, 0)) |
             BIT(key, 21, 7) | BIT(key, 20, 4) | BIT(key, 19, 1);
    out[8] = (BIT(fields[4], 4, 7) | BIT(fields[4], 3, 6) | BIT(fields[4], 2, 4) | BIT(fields[4], 1, 2) |
              BIT(fields[4], 0, 1)) |
             BIT(key, 18, 5) | BIT(key, 17, 3) | BIT(key, 16, 0);
    out[9] = (BIT(fields[5], 4, 7) | BIT(fields[5], 3, 4) | BIT(fields[5], 2, 3) | BIT(fields[5], 1, 1) |
              BIT(fields[5], 0, 0)) |
             BIT(key, 15, 6) | BIT(key, 14, 5) | BIT(key, 13, 2);
    out[10] = (BIT(fields[6], 4, 6) | BIT(fields[6], 3, 5) | BIT(fields[6], 2, 3) | BIT(fields[6], 1, 2) |
               BIT(fields[6], 0, 0)) |
              BIT(key, 12, 7) | BIT(key, 11, 4) | BIT(key, 10, 1);
    out[11] = (BIT(fields[7], 4, 7) | BIT(fields[7], 3, 5) | BIT(fields[7], 2, 4) | BIT(fields[7], 1, 2) |
               BIT(fields[7], 0, 1)) |
              BIT(key, 9, 6) | BIT(key, 8, 3) | BIT(key, 7, 0);
    out[12] = (BIT(fields[8], 4, 6) | BIT(fields[8], 3, 4) | BIT(fields[8], 2, 3) | BIT(fields[8], 1, 1) |
               BIT(fields[8], 0, 0)) |
              BIT(key, 6, 7) | BIT(key, 5, 5) | BIT(key, 4, 2);
    out[13] = (BIT(fields[9], 4, 6) | BIT(fields[9], 3, 5) | BIT(fields[9], 2, 3) | BIT(fields[9], 1, 2) |
               BIT(fields[9], 0, 0)) |
              BIT(key, 3, 7) | BIT(key, 2, 4) | BIT(key, 1, 1);
    out[14] = (BIT(fields[10], 9, 7) | BIT(fields[10], 8, 6) | BIT(fields[10], 7, 4) | BIT(fields[10], 6, 3) |
               BIT(fields[10], 5, 1) | BIT(fields[10], 4, 0)) |
              BIT(key, 0, 5) | BIT(key, 31, 2);
    out[15] =
        (BIT(fields[10], 3, 6) | BIT(fields[10], 2, 5) | BIT(fields[10], 1, 3) | BIT(fields[10], 0, 2)) |
        BIT(key, 30, 7) | BIT(key, 29, 4);
    out[15] |= (u8)((BIT(fields[11], 9, 0)) | BIT(key, 28, 1));
    out[16] = (BIT(fields[11], 8, 7) | BIT(fields[11], 7, 5) | BIT(fields[11], 6, 4) | BIT(fields[11], 5, 3) |
               BIT(fields[11], 4, 1) | BIT(fields[11], 3, 0)) |
              BIT(key, 27, 6) | BIT(key, 26, 2);
    out[17] = (BIT(fields[11], 2, 7) | BIT(fields[11], 1, 5) | BIT(fields[11], 0, 4)) | BIT(key, 25, 6);
    out[17] |=
        (u8)((BIT(fields[12], 9, 3) | BIT(fields[12], 8, 1) | BIT(fields[12], 7, 0)) | BIT(key, 24, 2));
    out[18] = (BIT(fields[12], 6, 7) | BIT(fields[12], 5, 5) | BIT(fields[12], 4, 4) | BIT(fields[12], 3, 3) |
               BIT(fields[12], 2, 1) | BIT(fields[12], 1, 0)) |
              BIT(key, 23, 6) | BIT(key, 22, 2);
    out[19] = (BIT(fields[12], 0, 7)) | BIT(key, 21, 6);
    out[19] |= (u8)((BIT(fields[13], 9, 5) | BIT(fields[13], 8, 4) | BIT(fields[13], 7, 3) |
                     BIT(fields[13], 6, 1) | BIT(fields[13], 5, 0)) |
                    BIT(key, 20, 2));
    out[20] = (BIT(fields[13], 4, 6) | BIT(fields[13], 3, 5) | BIT(fields[13], 2, 3) | BIT(fields[13], 1, 2) |
               BIT(fields[13], 0, 0)) |
              BIT(key, 19, 7) | BIT(key, 18, 4) | BIT(key, 17, 1);
    out[21] = (BIT(fields[14], 9, 7) | BIT(fields[14], 8, 6) | BIT(fields[14], 7, 4) | BIT(fields[14], 6, 3) |
               BIT(fields[14], 5, 1) | BIT(fields[14], 4, 0)) |
              BIT(key, 16, 5) | BIT(key, 15, 2);
    out[22] =
        (BIT(fields[14], 3, 6) | BIT(fields[14], 2, 5) | BIT(fields[14], 1, 3) | BIT(fields[14], 0, 2)) |
        BIT(key, 14, 7) | BIT(key, 13, 4);
    out[22] |= (u8)((BIT(fields[15], 9, 0)) | BIT(key, 12, 1));
    out[23] = (BIT(fields[15], 8, 7) | BIT(fields[15], 7, 5) | BIT(fields[15], 6, 4) | BIT(fields[15], 5, 3) |
               BIT(fields[15], 4, 1) | BIT(fields[15], 3, 0)) |
              BIT(key, 11, 6) | BIT(key, 10, 2);
    out[24] = (BIT(fields[15], 2, 7) | BIT(fields[15], 1, 5) | BIT(fields[15], 0, 4)) | BIT(key, 9, 6);
    out[24] |= (u8)((BIT(fields[16], 9, 2) | BIT(fields[16], 8, 1)) | BIT(key, 8, 3) | BIT(key, 7, 0));
    out[25] = (BIT(fields[16], 7, 7) | BIT(fields[16], 6, 6) | BIT(fields[16], 5, 4) | BIT(fields[16], 4, 3) |
               BIT(fields[16], 3, 2) | BIT(fields[16], 2, 0)) |
              BIT(key, 6, 5) | BIT(key, 5, 1);
    out[26] = (BIT(fields[16], 1, 7) | BIT(fields[16], 0, 6)) | BIT(key, 4, 5) | BIT(key, 3, 4) |
              BIT(key, 2, 3) | BIT(key, 1, 2) | BIT(key, 0, 1);
    out[26] &= 0xFE;
    count = 0;
    for (i = 0; i < 27; i++) {
        u8 value = out[(s32)i];

        count += value & 1;
        count += value >> 1 & 1;
        count += value >> 2 & 1;
        count += value >> 3 & 1;
        count += value >> 4 & 1;
        count += value >> 5 & 1;
        count += value >> 6 & 1;
        count += value >> 7 & 1;
    }
    out[26] |= (count & 1) != 0;
}
