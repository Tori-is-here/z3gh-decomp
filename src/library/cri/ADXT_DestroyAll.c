/* Adapted from Budokai3Decomp (https://github.com/manumastro/Budokai3Decomp), src/cri/adx/fz_ADXT_DestroyAll.c;
 * MIT License, Copyright (c) 2026 Budokai3Decomp contributors (LICENSES/Budokai3Decomp-MIT.txt). */
/* Taken from https://github.com/karamzov123/fzero-gx-decomp (src/dol/ADXT_DestroyAll.c, CC0-1.0); compiled with ee-gcc 2.96 -O2 -G0. */
#include "common.h"

typedef struct ADXTHandle {
    union {
        unsigned char padding_extent[68];
        struct {
            s8 used;
        } view_used;
    } fields;
} ADXTHandle;
enum {
    ADXT_MAX_HANDLES = 16,
    ADXT_STATUS_STOP = 0,
    ADXT_STATUS_DECODING_HEADER = 1,
    ADXT_STATUS_BUFFERING = 2,
    ADXT_STATUS_PLAYING = 3,
    ADXT_STATUS_DRAINING = 4,
    ADXT_STATUS_PLAY_END = 5,
    ADXT_STREAM_TYPE_MEMORY = 2,
    ADXT_STREAM_TYPE_SJ = 3,
    ADXT_STREAM_TYPE_LINKED = 4,
    ADXT_SECTOR_SIZE = 0x800,
    ADXT_INPUT_EXTRA_SIZE = 0x24,
    ADXT_OUTPUT_SIZE = 0x2000,
    ADXT_OUTPUT_DISTANCE = 0x2060,
    ADXT_DEFAULT_PAN = -128
};
extern ADXTHandle D_003B8910[];
void func_00156820(ADXTHandle *handle);
void ADXT_DestroyAll(void)
{
    ADXTHandle *handle;
    s32 index;
    for (index = 0; index < ADXT_MAX_HANDLES; index++) {
        handle = &D_003B8910[index];
        if (handle->fields.view_used.used == 1) {
            func_00156820(handle);
        }
    }
}
