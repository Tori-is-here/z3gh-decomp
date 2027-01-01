/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/adx/mk_adx_bahx.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* Taken from https://github.com/ShulkMaster/mk-deception (src/libadxgca/crimw/dev/adx/src/adxt/adx_bahx.c, CC0-1.0); compiled with ee-gcc 2.96 -O2 -G0. */
#include "common.h"

typedef struct AhxDecoder AhxDecoder;
typedef struct AdxBasicAhx {
    /* The preceding ADXB fields are not accessed by this backend adapter. */
    unsigned char reserved_00[0xB4];
    AhxDecoder *decoder;
    int max_decoded_samples;
    int max_decoded_blocks;
} AdxBasicAhx;
typedef void (*AhxSetDecodedSamplesFunc)(AhxDecoder *decoder, int samples);
#define ahxsetdecsmplfunc D_003B7674
extern AhxSetDecodedSamplesFunc ahxsetdecsmplfunc;
void ADXB_SetAhxDecSmpl(AdxBasicAhx *adxb, int samples)
{
    if (adxb->decoder != 0) {
        ahxsetdecsmplfunc(adxb->decoder, samples);
    }

    adxb->max_decoded_samples = samples;
    adxb->max_decoded_blocks = samples / 96;
}
