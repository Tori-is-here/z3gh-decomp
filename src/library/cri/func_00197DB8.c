#include "common.h"

typedef struct Chunk {
    u8 *data;
    s32 size;
} Chunk;

typedef struct Stream Stream;
typedef struct StreamTable {
    u8 pad_00[0xC];
    void (*release)(Stream *);
    void *unknown_10;
    void (*reset)(Stream *);
    void (*get)(Stream *, s32, s32, Chunk *);
    void (*unget)(Stream *, s32, Chunk *);
    void (*put)(Stream *, s32, Chunk *);
    void *(*header)(Stream *, s32);
} StreamTable;

struct Stream {
    StreamTable *table;
};

extern s32 D_003DEB14;
extern s32 D_0041EC20[];

u8 *func_0017F308(u8 *, s32, s32);
s32 func_0017F170(u8 *);

void func_00197DB8(Stream *arg0, s32 *arg1, u8 **arg2, s32 *arg3)
{
    Chunk chunk;
    u8 *start;
    u8 *data;
    u8 *end;
    s32 size;

    *arg1 = 0;
    *arg2 = 0;
    *arg3 = 0;
    arg0->table->get(arg0, 1, 0x7FFFFFFF, &chunk);
    start = func_0017F308(chunk.data, chunk.size, 0xCC);
    if (start == 0) {
        D_003DEB14++;
    } else if (func_0017F170(start) & 4) {
        if (start - chunk.data + 6 > chunk.size) {
            D_003DEB14++;
        } else {
            s8 code = start[5];
            *arg1 = D_0041EC20[(code >> 3) & 7];
            if (*arg1 == 3) {
                size = chunk.data - start + chunk.size;
                data = func_0017F308(start, size, 0x22);
                if (data != 0 && (func_0017F170(data) & 0x20)) {
                    end = func_0017F308(start, size, 2);
                    if (end == 0) {
                        D_003DEB14++;
                    } else {
                        *arg2 = data;
                        *arg3 = end - data;
                    }
                }
            }
        }
    }
    arg0->table->unget(arg0, 1, &chunk);
}
