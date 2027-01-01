#include "common.h"

typedef struct Row {
    u8 pad_00[0xC];
    s32 unknown_0C;
    u8 pad_10[0x64];
} Row;

typedef struct Column {
    s32 unknown_00;
    s32 slots[16];
} Column;

typedef struct Object {
    u8 pad_00[0x12C0];
    Row rows[20];
    u8 pad_1BD0[0x20];
    Column columns[20];
} Object;

void func_001A06D0(Object *arg0, s32 arg1, s32 arg2, s32 arg3)
{
    Row *row = arg0->rows;

    {
        Object *o = (Object *)((u8 *)arg0 + arg1 * 68);
        *(&o->columns[0].slots[arg2]) = arg3;
    }
    row[arg3].unknown_0C = arg1;
}
