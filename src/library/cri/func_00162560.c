#include "common.h"

typedef struct Chunk {
    u8 *data;
    s32 size;
} Chunk;

typedef struct Stream Stream;
typedef struct StreamTable {
    u8 pad_00[0x18];
    void (*get)(Stream *, s32, s32, Chunk *);
    void (*unget)(Stream *, s32, Chunk *);
    void (*put)(Stream *, s32, Chunk *);
    s32 (*count)(Stream *, s32);
} StreamTable;

struct Stream {
    StreamTable *table;
};

typedef struct Object {
    s8 unknown_00;
    s8 unknown_01;
    u8 pad_02[2];
    void *decoder;
    u8 pad_08[4];
    void *output;
    u8 pad_10[8];
    Stream *streams[2];
    u8 pad_20[0x28];
    s32 samples;
    u8 pad_4C[0x5C];
    s32 total;
} Object;

extern s32 D_003C79BC;

s32 func_00159D48(void *);
s32 func_0015B248(void *);
void func_00153988(void);
void func_001704D0(Chunk *, s32, Chunk *, Chunk *);
void *memset(void *, s32, u32);
void func_001539A0(void);
void func_00159D00(void *, s32);
void func_00159D18(void *, s32);
void func_0016E4E8(void *, s32);

void func_00162560(Object *arg0)
{
    Chunk first[2];
    Chunk second[2];
    s32 i;
    s32 count;
    s32 samples;
    s32 most;
    D_003C79BC = func_00159D48(arg0->output);

    count = func_0015B248(arg0->decoder);
    func_00153988();
    samples = arg0->samples;
    for (i = 0; i < count; i++) {
        arg0->streams[i]->table->get(arg0->streams[i], 0, samples * 2, &first[i]);
        samples = (u32)first[i].size / 2 < samples ? (u32)first[i].size / 2 : samples;
    }
    for (i = 0; i < count; i++) {
        func_001704D0(&first[i], samples * 2, &first[i], &second[i]);
        memset(first[i].data, 0, first[i].size);
        arg0->streams[i]->table->put(arg0->streams[i], 1, &first[i]);
        arg0->streams[i]->table->unget(arg0->streams[i], 0, &second[i]);
    }
    arg0->total += samples;
    func_001539A0();
    most = 0;
    for (i = 0; i < count; i++) {
        s32 left = (u32)arg0->streams[i]->table->count(arg0->streams[i], 1) / 2;
        most = left < most ? most : left;
    }
    if (most + func_00159D48(arg0->output) - arg0->total <= 0) {
        func_00159D00(arg0->output, 0);
        func_00159D18(arg0->output, 0);
        func_0016E4E8(arg0->output, 1);
        arg0->unknown_01 = 5;
    }
}
