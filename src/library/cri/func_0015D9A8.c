#include "common.h"

typedef struct Chunk {
    u16 *data;
    s32 size;
} Chunk;

typedef struct Stream {
    struct Methods *methods;
} Stream;

typedef struct Methods {
    u8 pad_00[0x18];
    void (*get)(Stream *, s32, s32, Chunk *);
    void (*unget)(Stream *, s32, Chunk *);
    void (*put)(Stream *, s32, Chunk *);
    s32 (*count)(Stream *, s32);
} Methods;

typedef struct Object {
    s8 unknown_00;
    s8 unknown_01;
    Stream *streams[2];
    Stream *input;
    u8 pad_10[0x1C];
    s32 unknown_2C;
    u8 pad_30[0x28];
    s32 channels;
    s32 unknown_5C;
    u8 pad_60[4];
    s32 unknown_64;
    u8 pad_68[0x18];
    s32 buffers[2];
    u16 unknown_88[2];
    u16 unknown_8C[2];
    u8 pad_90[0x238];
    u16 unknown_2C8[2];
    u16 unknown_2CC[2];
} Object;

void func_0015BE08(s32, s32, s32);
s32 func_0015CB30(Object *, Stream *);

void func_0015DB18(Object *);
void func_0015D9A8(Object *arg0)
{
    Chunk chunk;
    s32 i;
    s32 size;
    Stream *input = arg0->input;

    for (i = 0; i < arg0->channels; i++) {
        arg0->streams[i]->methods->get(arg0->streams[i], 1, 2, &chunk);
        if (chunk.size == 0)
            break;
        arg0->unknown_2C8[i] = (arg0->unknown_2CC[i] = *chunk.data);
        arg0->streams[i]->methods->unget(arg0->streams[i], 1, &chunk);
    }

    if (i < arg0->channels)
        return;
    for (i = 0; i < arg0->channels; i++) {
        arg0->unknown_88[i] = arg0->unknown_2C8[i];
        arg0->unknown_8C[i] = arg0->unknown_2CC[i];
    }

    size = func_0015CB30(arg0, input);
    if (size == 0)
        return;
    arg0->unknown_2C += size;
    for (i = 0; i < arg0->channels; i++)
        func_0015BE08(arg0->buffers[i], arg0->unknown_64, arg0->unknown_5C);

    arg0->unknown_01 = 2;
}
void func_0015DBB0(Object *arg0)
{
    if (arg0->unknown_01 == 1)
        func_0015D9A8(arg0);
    else if (arg0->unknown_01 == 2)
        func_0015DB18(arg0);
}
