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
    u8 pad_000[0x3F0];
    s32 unknown_3F0;
} Object;

s32 func_001828E0(Object *);
s32 func_00180030(Object *, s32);
s32 func_001808F8(Object *, Chunk *);
s32 func_001829B0(Object *, Stream *);
void func_001809A0(Object *, Stream *);
void func_00181058(Object *, Stream *);
void func_001812C8(Object *, Stream *);
void func_00181868(Object *, Stream *, s32);
void func_00181928(Object *, Stream *, s32);
s32 func_00181EE8(Object *, s32, Stream *);
s32 func_001807E8(Stream *);

s32 func_001805F8(Object *arg0, Stream *arg1)
{
    Chunk chunk;
    Chunk copy;
    s32 result;
    u32 type;
    s32 last;

    if (func_001828E0(arg0) != 0)
        return func_00180030(NULL, 0xFF03020C);
    arg0->unknown_3F0 = 0;
    arg1->table->get(arg1, 1, 0x7FFFFFFF, &chunk);
    arg1->table->unget(arg1, 1, &chunk);
    copy.data = chunk.data;
    copy.size = chunk.size;
    if (func_001808F8(arg0, &copy) == 2)
        return func_001829B0(arg0, arg1);
    last = 0;
    for (;;) {
        result = func_00181EE8(arg0, -1, arg1);
        if (result != 0)
            return func_00180030(arg0, result);
        type = func_001807E8(arg1);
        if (type == 0 || (type & 3) != 0)
            break;
        switch (type) {
        case 0x40:
            last = 0x40;
            func_001809A0(arg0, arg1);
            break;
        case 8:
            last = 8;
            func_00181058(arg0, arg1);
            break;
        case 4:
            last = 4;
            func_001812C8(arg0, arg1);
            break;
        case 0x10:
            func_00181868(arg0, arg1, last);
            break;
        case 0x20:
            func_00181928(arg0, arg1, last);
            break;
        }
    }
    return 0;
}
