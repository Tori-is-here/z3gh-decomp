#include "common.h"

typedef struct Row {
    s32 unknown_00;
    s32 unknown_04[3];
} Row;

typedef struct Table {
    s32 unknown_00;
    s32 unknown_04;
    Row *rows;
    s32 unknown_0C;
    s32 kind;
} Table;

typedef struct Object {
    u8 pad_0000[0x1E00];
    Table table;
} Object;

s32 func_00191F78(Object *);
s32 func_00191D58(Object *, u32);
void func_001A1850(s32 *, s32, s32, s32, s32);
void func_0018F0B8(Object *, s32, s32, s32 *);

s32 func_001A1500(Object *arg0, s32 arg1, s32 arg2, s32 arg3)
{
    Table *table = &arg0->table;
    s32 kind;
    s32 *data;
    Row *row;
    Row *rows;

    if (func_00191F78(arg0) != 0)
        return func_00191D58(NULL, 0xFF000191);
    kind = table->kind;
    rows = table->rows;
    if (kind == 8)
        return func_00191D58(arg0, 0xFF000602);
    data = rows[arg1].unknown_04;
    func_001A1850(data, arg2, arg3, 0, 0);
    func_0018F0B8(arg0, kind, arg1, data);
    return 0;
}
