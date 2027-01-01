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
    u8 pad_00[4];
    void *decoder;
    Stream *input;
    Stream *outputs[2];
    Chunk range;
    Chunk ranges[2];
    s32 unknown_2C;
    s32 unknown_30;
    s32 unknown_34;
    u8 pad_38[8];
    s32 unknown_40;
    s32 unknown_44;
    u8 pad_48[8];
    void (*unknown_50)(s32, s32, u8 *, s32);
    s32 unknown_54;
} Object;

s32 func_00152290(void *);
s32 func_00152668(void *);
s32 func_00152670(void *);
void func_001704D0(Chunk *, s32, Chunk *, Chunk *);
s32 func_001521E8(void *);
void func_00152628(void *);

void func_0015AA60(Object *arg0)
{
    Chunk first;
    Chunk second;
    Stream *input = arg0->input;
    void *decoder = arg0->decoder;
    s32 left;
    s32 used;
    s32 count;
    s32 i;

    left = func_00152290(decoder);
    used = func_00152668(decoder);
    count = func_00152670(decoder);
    left -= arg0->unknown_34;
    if (left <= count)
        count = left;
    func_001704D0(&arg0->range, used, &first, &second);
    input->table->put(input, 0, &first);
    input->table->unget(input, 1, &second);
    for (i = 0; i < func_001521E8(arg0->decoder); i++) {
        func_001704D0(&arg0->ranges[i], count * 2, &first, &second);
        if (arg0->unknown_50 != NULL)
            arg0->unknown_50(arg0->unknown_54, i, first.data, first.size);
        arg0->outputs[i]->table->put(arg0->outputs[i], 1, &first);
        arg0->outputs[i]->table->unget(arg0->outputs[i], 0, &second);
    }
    arg0->unknown_2C += count;
    arg0->unknown_30 += used;
    arg0->unknown_34 += count;
    arg0->unknown_40 += count;
    arg0->unknown_44 += used;
    func_00152628(decoder);
}
