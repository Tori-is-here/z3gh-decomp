#include "common.h"

typedef struct Source {
    u8 pad_00[0x7C];
    volatile u16 unknown_7C;
    u8 pad_7E[2];
    volatile s64 unknown_80;
    u8 *volatile data;
} Source;
typedef struct State {
    s32 words[4];
} State;
typedef struct Stream {
    struct Methods *methods;
} Stream;
typedef struct Methods {
    u8 pad_00[0x24];
    s32 (*unknown_24)(Stream *, s32);
} Methods;
typedef struct Object {
    u8 pad_000[0xC];
    Stream *file;
    u8 pad_010[0x20];
    s32 position;
    u8 pad_034[8];
    s32 total;
    u8 pad_040[4];
    s32 block;
    u8 pad_048[0x10];
    s32 channels;
    u8 pad_05C[0x24];
    volatile Source *sources[2];
    u16 first[2];
    u16 second[2];
    s16 left[32];
    s16 right[32];
    u8 pad_110[0x180];
    s16 scales[4];
    s64 times[2];
    State states[2];
    u8 pad_2C8[8];
    s16 seed;
    s16 multiplier;
    s16 increment;
} Object;
s32 func_0015C038(Object *, s32, s32, s16 **);
void *memset(void *, s32, u32);
s32 func_0015C1A8(Object *, s32);
void func_0015BC90(u8 *, u16 *, u16 *);
void func_0015C408(Object *, s32);
s32 func_0015B9F0(void *, s32, s32, void *);
s32 func_0015C690(Object *arg0)
{
    s16 first;
    s16 second;
    s32 j;
    s16 *buffers[2];
    s32 size = arg0->total - arg0->position;
    buffers[0] = arg0->left;
    buffers[1] = arg0->right;
    if (arg0->block < size)
        size = arg0->block;
    if (func_0015C038(arg0, arg0->position, size, buffers) == 0)
        return 0;
    if (arg0->block > size) {
        s32 i = 0;
        for (; i < arg0->channels; i++) {
            if (buffers[i])
                memset(size + buffers[i], 0, (arg0->block - size) * 2);
        }
    }
    arg0->position += arg0->block;
    for (j = 0; arg0->channels > j; j++) {
        s64 temp;
        func_0015C1A8(arg0, j);
        temp = arg0->sources[j]->unknown_80;
        arg0->scales[j] = arg0->sources[j]->unknown_7C;
        arg0->times[j] = temp;
        func_0015BC90(arg0->sources[j]->data, &first, &second);
        arg0->first[j] = first;
        arg0->second[j] = second;
        func_0015C408(arg0, j);
    }

    return arg0->block;
}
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
s32 func_0015C980(Object *arg0)
{
    s32 total = 0;
    Stream *stream = arg0->file;
    do {
        if (stream->methods->unknown_24(stream, 0) / 18 / arg0->channels <= 0)
            break;
        if (func_0015C690(arg0) == 0)
            break;
        total += func_0015C850(arg0);
    } while (arg0->position < arg0->total);
    return total;
}
