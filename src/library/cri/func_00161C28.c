#include "common.h"

typedef struct Chunk {
    u8 *data;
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

typedef struct Object {
    s8 unknown_00[4];
    s32 decoder;
    u8 pad_08[0xC];
    Stream *stream;
    u8 pad_18[0x30];
    s32 unknown_48;
    u8 pad_4C[0x4C];
    s8 unknown_98;
    u8 pad_99[0xB];
    s32 unknown_A4;
} Object;

s32 func_00153B18(u8 *, s32, s16 *);
s32 func_001543F0(u8 *, s32, s16 *);
s32 func_0015A218(s32);
void func_0015A270(s32, s32);
void func_0015A2E0(s32);
void func_0015A310(s32);
void func_0015AD68(s32);
s32 func_0015B0F8(s32);
void func_0015B1E8(s32, s32);
void func_0015B1F8(s32, s32);
void func_0015B208(s32, s32);
s32 func_0015B2A8(s32);
void func_00160FF0(Object *, s32);

void func_00161C28(Object *arg0)
{
    Chunk first;
    Chunk first_rest;
    Chunk second;
    Chunk second_rest;
    s16 a;
    s16 b;
    s32 first_skip;
    s32 second_skip;
    s16 skip;
    s32 skip2;
    s32 found;
    s32 again;
    s32 decoder = arg0->decoder;
    Stream *stream = arg0->stream;

    if (arg0->unknown_98 == 0)
        return;
    b = 0;
    stream->methods->get(stream, 1, 0x7FFFFFFF, &first);
    stream->methods->get(stream, 1, 0x7FFFFFFF, &second);
    if (func_001543F0(first.data, first.size, &a) != 0) {
        func_00160FF0(arg0, 0);
        stream->methods->unget(stream, 1, &second);
        stream->methods->unget(stream, 1, &first);
        return;
    } else {
        skip = a;
        first_skip = a;
        found = func_00153B18(first.data + first_skip, first.size - first_skip, &a);
        again = -1;
        if (found != 0)
            again = func_00153B18(second.data, second.size, &b);
        first_skip += a;
        second_skip = b;
        if (found != 0 && again != 0) {
            stream->methods->unget(stream, 1, &second);
            stream->methods->unget(stream, 1, &first);
            func_00160FF0(arg0, 0);
            return;
        }
        if (found == 0) {
            stream->methods->unget(stream, 1, &second);
            func_001704D0(&first, first_skip, &first, &first_rest);
            stream->methods->put(stream, 0, &first);
            stream->methods->unget(stream, 1, &first_rest);
        } else {
            stream->methods->put(stream, 0, &first);
            func_001704D0(&second, second_skip, &second, &second_rest);
            stream->methods->put(stream, 0, &second);
            stream->methods->unget(stream, 1, &second_rest);
        }
        arg0->unknown_A4 += func_0015B0F8(decoder);
        func_0015A310(decoder);
        func_0015A2E0(decoder);
        func_0015AD68(decoder);
        if (func_0015A218(decoder) != 2) {
            func_00160FF0(arg0, 0);
        } else {
            func_0015A270(decoder, arg0->unknown_48);
            func_0015B1E8(decoder, func_0015B2A8(decoder));
            func_0015B208(decoder, 0);
            func_0015B1F8(decoder, 0);
        }
    }
}
