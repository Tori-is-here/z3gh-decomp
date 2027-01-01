#include "common.h"

typedef struct Filter {
    u8 unknown_00[0x7C];
    s16 step;
    f64 scale;
} Filter;

typedef struct Object {
    u8 unknown_000[0x44];
    s32 samples;
    u8 unknown_048[0xC];
    s32 bits;
    u8 unknown_058[0x28];
    Filter *filters[2];
    u8 unknown_088[0x88];
    s16 raw[2][32];
    s16 scaled[2][32];
    s16 decoded[2][32];
    u8 unknown_290[0x18];
    u8 packed[2][16];
} Object;

s16 func_0015BFF0(Filter *, s32);

#define LIMIT(x) ((x) > 32767 ? 32767 : (x) < -32768 ? -32768 : (x))
#define LIMIT_CODE(x) ((x) >= 7 ? 7 : (x) < -8 ? -8 : (x))

void func_0015C408(Object *arg0, s32 arg1)
{
    s32 used = 0;
    s16 *samples = arg0->raw[arg1];
    s16 *scaled = arg0->scaled[arg1];
    s16 *decoded = arg0->decoded[arg1];
    u8 *packed = arg0->packed[arg1];
    s32 count = 8 / arg0->bits;
    Filter *filter = arg0->filters[arg1];
    s32 index = -1;
    s32 i;

    for (i = 0; i < arg0->samples; i++) {
        s32 value;
        s32 result;
        s32 code;
        s32 shift;
        samples[i] = func_0015BFF0(filter, i);
        value = samples[i] * filter->scale;
        value = LIMIT(value);
        scaled[i] = value;
        value = ((s16)value < 0 ? value - 2340 : value + 2340) / 4681;
        code = LIMIT_CODE(value);
        value = code * filter->step * filter->scale;
        value = LIMIT(value);
        decoded[i] = value;
        if (i % count == 0) {
            index++;
            packed[index] = 0;
            used = 1;
        }
        shift = 8 - arg0->bits;
        code = (u8)(code << shift) >> shift;
        packed[index] |= code << ((count - used) * arg0->bits);
        used++;
    }
}
