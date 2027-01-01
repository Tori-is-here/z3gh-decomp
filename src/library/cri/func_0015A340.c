#include "common.h"

typedef struct Chunk {
    s8 *data;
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

void func_001704D0(Chunk *, s32, Chunk *, Chunk *);

typedef struct Decoder {
    u8 pad_00[0x14];
    s32 unknown_14;
    u8 pad_18[0x82];
    s16 unknown_9A;
    u8 pad_9C[0x4C];
    s32 unknown_E8;
} Decoder;

typedef struct Object {
    s8 unknown_00;
    s8 unknown_01;
    s8 unknown_02;
    s8 unknown_03;
    Decoder *decoder;
    Stream *stream;
    u8 pad_0C[0x4C];
    u8 header[0x40];
    s32 unknown_98;
} Object;

void func_00151FA8(Decoder *);
s32 func_00152048(Decoder *, s8 *, s32);
s32 func_001521D8(Decoder *);
void func_001555F8(const char *, const char *);
void *memcpy(void *, const void *, u32);

extern void (*D_003C3DE8)(Decoder *, s32);
extern const char D_00418CF0[];
extern const char D_00418D10[];

void func_0015A340(Object *arg0)
{
    Chunk chunk;
    Chunk rest;
    s32 i;
    s32 size;
    s32 type;
    Stream *stream = arg0->stream;
    Decoder *decoder = arg0->decoder;

    stream->methods->get(stream, 1, 0xC800, &chunk);
    for (i = 0; i < chunk.size; i++) {
        if (chunk.data[i] != 0)
            break;
    }

    func_001704D0(&chunk, i, &rest, &chunk);
    stream->methods->put(stream, 0, &rest);
    if (chunk.size < 16) {
        stream->methods->unget(stream, 1, &chunk);
        return;
    }
    size = func_00152048(decoder, chunk.data, chunk.size);
    if (size == 0 || chunk.size < size) {
        stream->methods->unget(stream, 1, &chunk);
        return;
    }
    if (size < 0) {
        if (decoder->unknown_9A != 0) {
            func_00151FA8(decoder);
            size = 0;
        } else {
            stream->methods->unget(stream, 1, &chunk);
            func_001555F8(D_00418CF0, D_00418D10);
            arg0->unknown_01 = 4;
            return;
        }
    }
    arg0->unknown_98 = size;
    if (func_001521D8(decoder) == 4)
        arg0->unknown_03 = 1;
    if (func_001521D8(decoder) == 2)
        memcpy(arg0->header, chunk.data, chunk.size < 65 ? chunk.size : 64);
    type = func_001521D8(decoder);
    if (type == 10 || type == 11 || type == 12 || type == 20 || type == 15) {
        stream->methods->unget(stream, 1, &chunk);
    } else {
        func_001704D0(&chunk, size, &chunk, &rest);
        stream->methods->put(stream, 0, &chunk);
        stream->methods->unget(stream, 1, &rest);
    }
    if (decoder->unknown_E8 != 0 && D_003C3DE8 != 0)
        D_003C3DE8(decoder, decoder->unknown_14);
    arg0->unknown_01 = 2;
}
