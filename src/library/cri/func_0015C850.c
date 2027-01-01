#include "common.h"

typedef struct State {
    s32 words[4];
} State;

typedef struct Object {
    u8 pad_000[0xC];
    void *file;
    u8 pad_010[0x48];
    s32 channels;
    u8 pad_05C[0x234];
    s16 scales[12];
    State states[2];
    u8 pad_2C8[8];
    s16 seed;
    s16 multiplier;
    s16 increment;
} Object;

s32 func_0015B9F0(void *, s32, s32, void *);

s32 func_0015C850(Object *arg0)
{
    u32 written = 0;
    u8 byte;
    void *file = arg0->file;
    s32 i = 0;

    for (; i < arg0->channels; i++) {
        s32 value = (s16)(arg0->seed ^ (arg0->scales[i] - 1));
        State *state = &arg0->states[i];
        arg0->seed = (arg0->seed * arg0->multiplier + arg0->increment) & 0x7FFF;
        if (!state->words[0] && !state->words[1] && !state->words[2] && !state->words[3])
            value = 0;
        byte = value >> 8;
        func_0015B9F0(&byte, 1, 1, file);
        byte = value;
        func_0015B9F0(&byte, 1, 1, file);
        func_0015B9F0(state, 1, 16, file);
        written += 18;
    }

    return written;
}
