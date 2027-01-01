#include "common.h"

typedef struct Chunk {
    u8 *data;
    s32 size;
} Chunk;

typedef struct Stream Stream;
typedef struct StreamTable {
    u8 pad_00[0xC];
    void (*destroy)(Stream *);
    u8 pad_10[8];
    void (*get)(Stream *, s32, s32, Chunk *);
    void (*unget)(Stream *, s32, Chunk *);
    void (*put)(Stream *, s32, Chunk *);
    s32 (*count)(Stream *, s32);
} StreamTable;

struct Stream {
    StreamTable *table;
};

typedef struct Decoder Decoder;
typedef struct Source {
    u8 pad_00[0x14];
    Stream *output;
} Source;

extern u8 D_003BC458[];
extern u8 D_003BC058[];

void func_0015D288(void);
Stream *func_0016F5A0(void *, s32, s32);
Stream *func_0016F060(void *, s32);
Decoder *func_0015D2E8(s32, Stream **, Stream *);
void func_0015D898(Decoder *, s32, s32, s32);
void func_0015D528(Decoder *);
void func_0015DBF0(void);
void *memcpy(void *, const void *, u32);
void func_0015D650(Decoder *);
void func_0015D4B8(Decoder *);
void func_0015D2B8(void);

void func_00157908(Source *arg0, s32 arg1, s32 arg2, s32 arg3)
{
    Stream *inputs[2];
    Chunk from;
    Chunk to;
    Stream *buffer;
    Stream *output;
    Decoder *decoder;

    func_0015D288();
    buffer = func_0016F5A0(D_003BC058, 0x400, 0);
    inputs[0] = func_0016F060(D_003BC458, 0x20);
    inputs[1] = func_0016F060(D_003BC458 + 0x20, 0x20);
    output = arg0->output;
    decoder = func_0015D2E8(2, inputs, buffer);
    func_0015D898(decoder, arg1, arg2, arg3);
    func_0015D528(decoder);
    func_0015DBF0();
    buffer->table->get(buffer, 1, 0x400, &from);
    if (from.size == 0) {
        for (;;) {
        }
    }
    output->table->get(output, 0, from.size, &to);
    if (to.size < from.size) {
        for (;;) {
        }
    }
    memcpy(to.data, from.data, from.size);
    buffer->table->put(buffer, 0, &from);
    output->table->put(output, 1, &to);
    func_0015D650(decoder);
    func_0015D4B8(decoder);
    buffer->table->destroy(buffer);
    inputs[1]->table->destroy(inputs[1]);
    inputs[0]->table->destroy(inputs[0]);
    func_0015D2B8();
}
