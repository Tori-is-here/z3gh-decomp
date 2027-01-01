#include "common.h"

typedef struct Row {
    s32 unknown_00;
    u8 pad_04[0x70];
} Row;

typedef struct Column {
    u8 pad_00[0x10];
    s32 unknown_10;
    u8 pad_14[0x30];
} Column;

typedef struct Object {
    u8 pad_00[0x12D0];
    Row rows[20];
    Column columns[1];
} Object;

void func_001A0710(Object *arg0, s32 row, s32 column)
{
    Column *c = &arg0->columns[column];
    Row *r = &arg0->rows[row];

    c->unknown_10 = row;
    r->unknown_00 = column;
}
