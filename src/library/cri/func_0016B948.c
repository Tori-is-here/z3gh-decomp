#include "common.h"

typedef struct Row {
    s32 unknown_00;
    s32 unknown_04;
    s32 unknown_08;
    s32 unknown_0C;
    s32 unknown_10;
    s32 unknown_14;
    s32 state;
    s32 unknown_1C;
} Row;
typedef struct Group {
    u8 pad_00[0x10];
    s32 current;
    s32 count;
    void *unknown_18;
    s32 unknown_1C;
    u8 pad_20[8];
    Row channels[16];
} Group;
typedef struct Object {
    s8 unknown_00;
    s8 unknown_01;
    s8 unknown_02;
    s8 unknown_03;
    s8 unknown_04;
    u8 pad_05[0xB];
    Group group;
} Object;
void func_0016B820(Object *);
extern const char D_0041B4F8[];
void func_0016AE80(Object *, s32, s32, s32, s32);
void func_0016B578(void);
void func_0016B640(const char *);
s32 func_0015E150(void *);
s32 func_0015E178(void *);
void func_0016B948(Object *arg0)
{
    Row *row;

    if (arg0->group.unknown_18 == NULL) {
        func_0016B640(D_0041B4F8);
        return;
    }
    row = &arg0->group.channels[arg0->group.current];
    switch (func_0015E150(arg0->group.unknown_18)) {
    case 2:
        row->unknown_1C = func_0015E178(arg0->group.unknown_18);
        break;
    case 3:
        row->unknown_1C = arg0->group.unknown_1C;
        row->state = 2;
        break;
    case 4:
        arg0->unknown_01 = 3;
        break;
    }
}
void func_0016BA10(Object *arg0)
{
    s32 a = 0;
    s32 b = 0;
    s32 c = 0;
    s32 d = 0;
    if (arg0->group.unknown_18 == NULL)
        return;
    if (arg0->unknown_03 == 1) {
        Row *row = &arg0->group.channels[arg0->group.current];
        c = row->unknown_10;
        a = row->unknown_04;
        b = row->unknown_0C;
        d = row->unknown_14;
    }
    arg0->group.current = (arg0->group.current + 1) % 16;
    arg0->group.count--;
    if (arg0->group.count <= 0) {
        func_0016B578();
        arg0->unknown_01 = 1;
    }
    if (arg0->unknown_03 == 1)
        func_0016AE80(arg0, a, b, c, d);
}

void func_0016BB18(Object *arg0)
{
    if (arg0->unknown_04 == 1)
        return;
    if (arg0->unknown_01 != 2)
        return;
    if (arg0->group.count <= 0)
        return;
    if (arg0->group.channels[arg0->group.current].state == 1)
        func_0016B948(arg0);
    if (arg0->group.channels[arg0->group.current].state == 2)
        func_0016BA10(arg0);
    if (arg0->group.channels[arg0->group.current].state != 0)
        return;
    func_0016B820(arg0);
}
