#include "common.h"

typedef struct First {
    s32 words[9];
} First;

typedef struct Second {
    s32 words[3];
} Second;

typedef struct Third {
    s32 words[6];
} Third;

typedef struct Object {
    s32 unknown_00;
    s32 unknown_04;
    s32 unknown_08;
    s32 unknown_0C;
    u8 pad_10[0x890];
    First unknown_8A0;
    u8 pad_8C4[0x200];
    Second unknown_AC4;
    s32 unknown_AD0;
    u8 pad_AD4[0x22C];
    Third unknown_D00;
} Object;

void func_00191058(s32 *);
void func_0019E718(s32 *, s32);

void func_0019D0B0(Object *arg0)
{
    First *first = &arg0->unknown_8A0;
    Third *third = &arg0->unknown_D00;
    Second *second = &arg0->unknown_AC4;

    arg0->unknown_00 = 0;
    arg0->unknown_04 = 0;
    arg0->unknown_08 = 0;
    func_00191058(&arg0->unknown_0C);
    first->words[0] = 0;
    first->words[1] = 0;
    first->words[2] = 0;
    first->words[3] = 0;
    first->words[4] = 0;
    first->words[5] = 0;
    first->words[6] = 0;
    first->words[7] = 0;
    first->words[8] = 0;
    second->words[0] = 0;
    second->words[1] = 0;
    second->words[2] = 0;
    func_0019E718(&arg0->unknown_AD0, 0x7FFFFFFF);
    third->words[0] = 0;
    third->words[1] = 0;
    third->words[3] = 0;
    third->words[4] = 0;
    third->words[5] = 0;
    third->words[2] = 1;
}
