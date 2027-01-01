#include "common.h"

typedef struct Stream Stream;
typedef struct StreamTable {
    u8 pad_00[0x24];
    s32 (*size)(Stream *, s32);
} StreamTable;

struct Stream {
    StreamTable *table;
};

typedef struct Object {
    s8 unknown_00;
    s8 unknown_01;
    s8 unknown_02;
    u8 pad_03[0x1];
    Stream *unknown_04;
    s32 unknown_08;
    s32 unknown_0C;
    s32 unknown_10;
    s32 unknown_14;
    s32 unknown_18;
    s32 unknown_1C;
    u8 pad_20[0xC];
    s32 unknown_2C;
    s32 unknown_30;
    u8 pad_34[0xC];
    s32 unknown_40;
    s8 unknown_44;
    u8 pad_45[0x13];
    s32 unknown_58;
    s32 unknown_5C;
} Object;

void func_00153988(void);
void func_001539A0(void);

void func_0015DCC0(Object *arg0, s32 arg1, s32 arg2, s32 arg3, Stream *arg4)
{
    func_00153988();
    arg0->unknown_01 = 1;
    arg0->unknown_02 = 0;
    arg0->unknown_04 = arg4;
    arg0->unknown_08 = arg1;
    arg0->unknown_0C = arg2;
    arg0->unknown_10 = arg3;
    arg0->unknown_14 = arg3 / 2048 + (arg3 % 2048 > 0);
    arg0->unknown_2C = 0x200;
    arg0->unknown_5C = 0xFFFFF;
    arg0->unknown_30 = arg0->unknown_14;
    arg0->unknown_58 = 0;
    if (arg4 != NULL) {
        s32 size = arg4->table->size(arg4, 0);
        size += arg4->table->size(arg4, 1);
        arg0->unknown_40 = size;
        arg0->unknown_18 = size;
        arg0->unknown_1C = size;
    }
    arg0->unknown_44 = 0;
    arg0->unknown_00 = 1;
    func_001539A0();
}
