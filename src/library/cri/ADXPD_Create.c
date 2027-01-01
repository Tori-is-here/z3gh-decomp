/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/adx/fz_ADXPD_Create.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* Taken from https://github.com/karamzov123/fzero-gx-decomp (src/dol/ADXPD_Create.c, CC0-1.0); compiled with ee-gcc 2.96 -O2 -G0. */
#include "common.h"

typedef struct AdxXpndParams {
    int channel_count;
    const signed char *input;
    int num_blocks;
    short *output_left;
    short *output_right;
} AdxXpndParams;
typedef struct AdxXpnd {
    int used;
    int index;
    int mode;
    int status;
    int num_decoded_blocks;
    AdxXpndParams params;
    short delay[2][2];
    short coefficients[2];
    short random_state;
    short random_multiplier;
    short random_increment;
    short reserved;
} AdxXpnd;
void func_001539B8(int cutoff, int sample_rate, short *coefficient0, short *coefficient1);
void *memset(void *destination, int value, unsigned long size);
extern AdxXpnd D_003C79C8[16];
AdxXpnd *ADXPD_Create(void)
{
    int index;
    AdxXpnd *candidate;
    AdxXpnd *decoder;
    candidate = D_003C79C8;
    for (index = 0; index < 16; candidate++, index++) {
        if (candidate->used == 0) {
            break;
        }
    }
    if (index == 16) {
        return 0;
    }
    decoder = &D_003C79C8[index];
    memset(decoder, 0, sizeof(*decoder));
    decoder->used = 1;
    decoder->index = index;
    decoder->mode = 0;
    decoder->status = 0;
    func_001539B8(500, 44100, &decoder->coefficients[0], &decoder->coefficients[1]);
    memset(decoder->delay, 0, sizeof(decoder->delay));
    return decoder;
}
