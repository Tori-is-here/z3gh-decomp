#include "common.h"

typedef struct Object Object;
typedef s32 (*Handler)(Object *, s32, s32, s32);
typedef struct Row {
    u8 pad_00[0xC];
    Handler *handlers;
    u8 pad_10[0x34];
} Row;

struct Object {
    u8 pad_0000[0x1BE0];
    Row rows[9];
};

s32 func_001A0748(Object *arg0, s32 arg1)
{
    s32 i;
    s32 result = 0;
    Row *row = arg0->rows;

    for (i = 0; i < 9; i++, row++) {
        if (row->handlers != NULL) {
            result = row->handlers[arg1](arg0, 0, 0, 0);
            if (result != 0)
                break;
        }
    }
    return result;
}
