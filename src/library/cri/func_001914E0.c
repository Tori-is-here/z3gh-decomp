#include "common.h"

typedef struct Inner {
    s32 unknown_00;
    s32 unknown_04;
    s32 unknown_08;
    s32 unknown_0C;
    u8 pad_10[0x10];
    u8 unknown_20[0x1C];
    s32 unknown_3C;
    s32 unknown_40;
    s32 unknown_44;
    s32 unknown_48;
    s32 unknown_4C[4];
    s32 unknown_5C[4];
} Inner;

s32 func_001A1EF8(s32, s32 *);
s32 func_001A22E0(s32, s32 *, s32 *);
s32 func_001A2728(s32, s32 *);
void func_00191638(s32, Inner *);
void func_001916C8(s32, void *);
s32 func_00191780(s32, s32, s32);
void func_001917F8(s32, s32, void *);
void func_00191890(s32, s32, void *);

void func_001914E0(s32 arg0, Inner *arg1)
{
    s32 c;
    s32 d;
    s32 b;
    s32 a;
    s32 total;

    if (!func_001A1EF8(arg0, &a))
        a = 0;
    if (a) {
        if (!func_001A22E0(arg0, &b, &c)) {
            b = 0;
            c = 0;
        }
        arg1->unknown_08 = c;
        arg1->unknown_04 = b;
        total = b * 100 + c;
        if (!func_001A2728(arg0, &d))
            d = 0;
        if (total <= 109)
            d = -d;
        arg1->unknown_0C = d;
        func_00191638(arg0, arg1);
        func_001916C8(arg0, arg1->unknown_20);
        arg1->unknown_3C = func_00191780(arg0, 0xBD, 0xBD);
        arg1->unknown_40 = func_00191780(arg0, 0xBF, 0xBF);
        arg1->unknown_44 = func_00191780(arg0, 0xC0, 0xDF);
        arg1->unknown_48 = func_00191780(arg0, 0xE0, 0xEF);
        func_001917F8(arg0, arg1->unknown_44, arg1->unknown_4C);
        func_00191890(arg0, arg1->unknown_48, arg1->unknown_5C);
        arg1->unknown_00 = 1;
    }
}
