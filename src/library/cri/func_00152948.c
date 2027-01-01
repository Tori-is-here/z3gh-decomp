#include "common.h"

typedef struct Input {
    s32 unknown_00;
    s32 unknown_04;
    s32 unit;
    s32 rate;
    s32 block;
    u8 *output;
    s32 unknown_18;
    s32 unknown_1C;
    s32 position;
    s32 unknown_24;
    s32 total;
} Input;

typedef struct Object {
    u8 pad_00[8];
    void *decoder;
    u8 pad_0C[0x34];
    s32 limit;
    s32 extra;
    Input input;
    u8 pad_74[0x1C];
    s32 samples;
    s32 bytes;
    u8 pad_98[0x50];
    s32 unknown_E8;
} Object;

s32 func_00163000(void *);
void func_001528B8(u8 *, s32, s32, s32);
void func_00152928(u8 *, s32, s32, s32);

void func_00152948(Object *arg0)
{
    Input *input = &arg0->input;
    s32 block = input->block;
    s32 rate = input->rate;
    u8 *output = input->output;
    s32 limit = arg0->limit;
    s32 extra = arg0->extra;
    s32 position = input->position;
    s32 padding = block - (input->total + block - 1) % block;
    s32 blocks = (input->total + block - 1) / block;
    s32 count = func_00163000(arg0->decoder);
    s32 last;
    s32 unit = input->unit;
    s32 left = padding - 1;
    s32 samples = count * block / unit;

    arg0->bytes = count * rate;
    last = 0;
    if (count >= blocks * unit) {
        last = 1;
    }
    if (last)
        samples -= left;
    position = samples + position;
    arg0->samples = samples;
    if (position >= limit) {
        position -= limit;
        if (input->unit == 2 || arg0->unknown_E8)
            func_001528B8(output, limit, extra, position);
        else
            func_00152928(output, limit, extra, position);
    }
}
