/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/adx/mk_adx_bahx.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* Taken from https://github.com/ShulkMaster/mk-deception (src/libadxgca/crimw/dev/adx/src/adxt/adx_bahx.c, CC0-1.0); compiled with ee-gcc 2.96 -O2 -G0. */
#include "common.h"

typedef struct AhxDecoder AhxDecoder;
typedef struct AdxBasicAhx {

    unsigned char reserved_00[0xB4];
    AhxDecoder *decoder;
    int max_decoded_samples;
    int max_decoded_blocks;
} AdxBasicAhx;
typedef void (*AhxTermSupplyFunc)(AhxDecoder *decoder);
extern AhxTermSupplyFunc D_003B7670;
void ADXB_AhxTermSupply(AdxBasicAhx *adxb)
{
    if (adxb->decoder != 0) {
        D_003B7670(adxb->decoder);
    }
}
