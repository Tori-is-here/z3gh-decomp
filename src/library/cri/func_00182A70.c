#include "common.h"

typedef struct Info {
    s32 words[32];
} Info;

typedef struct Object {
    u8 pad_000[0x1D0];
    Info info;
    u8 pad_250[0x58];
    s32 unknown_2A8;
    s32 unknown_2AC;
    u8 pad_2B0[4];
    s32 unknown_2B4;
    s32 unknown_2B8;
    s32 unknown_2BC;
    u8 pad_2C0[0xF0];
    s32 unknown_3B0;
} Object;

void func_00176A80(s32, Info *);
void func_00176AA8(s32, s32 *);
void func_00176AD0(s32, s32 *, s32 *, s32 *);
void func_00176AF8(s32, s32 *, s32 *);

void func_00182A70(Object *arg0)
{
    Info info;
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 e;
    s32 f;

    func_00176A80(arg0->unknown_3B0, &info);
    func_00176AA8(arg0->unknown_3B0, &a);
    func_00176AD0(arg0->unknown_3B0, &b, &c, &d);
    func_00176AF8(arg0->unknown_3B0, &e, &f);
    arg0->info = info;
    arg0->unknown_2A8 = a;
    arg0->unknown_2AC = b / 2048;
    arg0->unknown_2BC = c;
    arg0->unknown_2B4 = e;
    arg0->unknown_2B8 = f;
}
