#include "common.h"

typedef struct Delay {
    u8 pad_00[8];
    s16 first;
    s16 second;
} Delay;
typedef struct Filter {
    s32 unknown_00;
    s16 coefficient_0;
    s16 coefficient_1;
    s16 history_0;
    s16 history_1;
    u8 pad_0C[8];
    s32 count;
    s16 samples[48];
    s32 peak;
    s16 step;
    f64 scale;
    Delay *delay;
} Filter;
typedef struct Row {
    s16 samples[32];
} Row;
typedef struct Object {
    u8 pad_000[0x44];
    s32 count;
    u8 pad_048[0x38];
    Filter *filters[2];
    s16 first[2];
    s16 second[2];
    Row raw[2];
} Object;

void func_0015BC80(Delay *, s16, s16);
s16 func_0015BCA8(Delay *, s16);
void func_0015BE60(Filter *, s16, s16);
void func_0015BF58(Filter *);
s16 func_0015BFF0(Filter *, s32);
void func_0015C028(Filter *, s32, s8);

#define LIMIT(x) ((x) > 32767 ? 32767 : (x) < -32768 ? -32768 : (x))

static inline s16 limit(s32 value) { return value > 32767 ? 32767 : value < -32768 ? -32768 : value; }
static inline s32 limit_code(s32 value) { return value >= 7 ? 7 : value < -8 ? -8 : value; }

void func_0015BC90(Delay *delay, s16 *first, s16 *second)
{
    *first = delay->first;
    *second = delay->second;
}

void func_0015BE70(Filter *filter, s32 index, s16 sample)
{
    s32 i;
    s16 result;
    s32 level;
    if (index == 0) {
        for (i = 0; i < filter->count; i++) {
            filter->samples[i] = 0;
        }
        filter->peak = 0;
    }
    if (filter != 0) {
        s32 value = sample - ((filter->coefficient_0 * filter->history_0) >> 12) -
                    ((filter->coefficient_1 * filter->history_1) >> 12);
        filter->samples[index] = result = LIMIT(value);
        level = result < 0 ? -result : result;
        if (filter->peak < level) {
            filter->peak = level;
        }
        filter->history_1 = filter->history_0;
        filter->history_0 = sample;
    }
}

s32 func_0015C1A8(Object *arg0, s32 arg1)
{
    s16 first;
    s16 second;
    s32 i;
    Filter *filter = arg0->filters[arg1];
    Delay *delay = filter->delay;
    func_0015BE60(filter, arg0->first[arg1], arg0->second[arg1]);
    for (i = 0; i < arg0->count; i++) {
        func_0015BE70(filter, i, *(&arg0->raw[arg1].samples[i]));
    }
    func_0015BF58(filter);
    func_0015BC80(filter->delay, arg0->first[arg1], arg0->second[arg1]);
    for (i = 0; i < arg0->count; i++) {
        s32 value;
        s32 sample = *(&arg0->raw[arg1].samples[i]);
        func_0015BC90(delay, &first, &second);
        func_0015BE60(filter, first, second);
        func_0015BE70(filter, i, sample);
        value = func_0015BFF0(filter, i) * filter->scale;
        value = limit(value);
        value = (value < 0 ? value - 2340 : value + 2340) / 4681;
        value = limit_code(value);
        func_0015C028(filter, i, value);
        value = value * filter->step;
        func_0015BCA8(filter->delay, limit(value));
    }
    return 0;
}
