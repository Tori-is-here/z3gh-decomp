#include "common.h"

typedef struct Table {
    u8 unknown_00[0x10];
} Table;

typedef struct Object {
    s32 unknown_00;
    Table tables[3];
} Object;

void func_001A4730(Table *, s32);

void func_001A46D0(Object *arg0, s32 arg1)
{
    s32 size = arg1 / 2 * 2;

    func_001A4730(&arg0->tables[0], size);
    func_001A4730(&arg0->tables[1], size / 2);
    func_001A4730(&arg0->tables[2], size / 2);
}
