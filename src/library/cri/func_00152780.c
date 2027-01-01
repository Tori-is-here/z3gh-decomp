#include "common.h"

typedef struct Info {
    s32 pad_00;
    s32 a;
    s32 b;
    s32 pad_0C;
    s32 c;
    s32 pad_14;
    s32 d;
    s32 pad_1C;
    s32 e;
    s32 f;
    s32 g;
} Info;

typedef struct Object {
    u8 pad_00[72];
    Info info;
    u8 pad_74[116];
    s32 unknown_E8;
} Object;

void func_001526D0(Object *, s32);
void func_00152728(Object *, s32);
void func_00152680(Object *, s32);

#define MIN(x, y) ((x) < (y) ? (x) : (y))

void func_00152780(Object *arg0)
{
    Info *info;
    s32 b;
    s32 a;
    s32 c;
    s32 d;
    s32 e;
    s32 f;
    s32 g;
    s32 limit;
    s32 first;
    s32 second;
    s32 third;
    s32 rest;
    s32 less;
    s32 n;
    s32 m;
    s32 end;
    s32 less2;
    s32 b2;
    s32 limit2;
    s32 d2;

    info = &arg0->info;
    b = info->b;
    a = info->a;
    limit = a / b;
    d = info->d;
    e = info->e;
    c = info->c;
    g = info->g;
    m = d - e + c - 1;
    first = m / c;
    n = g + c - 1;
    second = n / c;
    f = info->f;
    less = f > g;
    rest = n % c;
    rest = c - rest - 1;
    end = first * c;
    if (second < first) {
        less2 = e + end;
        first += less2 - rest < d;
    }
    f += less * rest;
    third = f / c;
    if (third < limit)
        limit = third;
    if (second < limit)
        limit = second;
    if (first < limit)
        limit = first;
    if (b == 2)
        func_001526D0(arg0, limit);
    else if (arg0->unknown_E8 != 0)
        func_00152728(arg0, limit);
    else
        func_00152680(arg0, limit);
}
