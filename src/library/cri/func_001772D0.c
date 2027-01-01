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

u8 *func_001777C8(void *, u8 *);
u8 *func_00177FF8(void *, u8 *);
u8 *func_00178118(void *, u8 *);
u8 *func_001784E8(void *, u8 *);
u8 *func_0017B540(void *, u8 *);
u8 *func_0017BA98(void *, u8 *);
void func_001704D0(Chunk *, s32, Chunk *, Chunk *);
s32 func_00181D90(Stream *);

void func_001772D0(void *arg0, Stream *arg1)
{
    Chunk chunk;
    Chunk rest;
    u32 type;
    u8 *next;

    while ((type = func_00181D90(arg1)) != 0) {
        arg1->table->get(arg1, 1, 0x7FFFFFFF, &chunk);
        next = NULL;
        switch (type) {
        case 0x40:
            next = func_001777C8(arg0, chunk.data);
            break;
        case 0x80:
            next = func_00177FF8(arg0, chunk.data);
            break;
        case 0x20:
            next = func_00178118(arg0, chunk.data);
            break;
        case 0x10:
            next = func_001784E8(arg0, chunk.data);
            break;
        case 8:
            next = func_0017B540(arg0, chunk.data);
            break;
        case 4:
            next = func_0017BA98(arg0, chunk.data);
            break;
        }
        if (next == NULL) {
            arg1->table->unget(arg1, 1, &chunk);
            break;
        }
        func_001704D0(&chunk, next - chunk.data, &chunk, &rest);
        arg1->table->put(arg1, 0, &chunk);
        arg1->table->unget(arg1, 1, &rest);
    }
}
