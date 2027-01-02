#include "common.h"

typedef struct Source {
    s32 x0;
    s32 x4;
    s32 x8;
    s32 xC;
    s32 x10;
    s32 x14;
    s32 x18;
    s32 x1C;
    s32 x20;
    s32 x24;
    s32 x28;
    s32 x2C;
    s32 x30;
    s32 x34;
} Source;

typedef struct Target {
    s32 x0;
    s32 type;
    s32 x8;
    s32 xC;
    s32 x10;
    s32 x14;
    s32 x18;
    s32 count;
    s32 first;
    s32 x24;
    s32 x28;
    s32 x2C;
    s32 second;
    s32 x34;
    s32 x38;
    s32 x3C;
} Target;

typedef struct Object {
    u8 pad_00[0x40];
    void *player;
} Object;

extern const char D_0041D0A0[];

s32 func_00185080(s32);
s32 func_001850C0(s32);
s32 func_0019FA28(void *, s32 *);
void func_0018B740(const char *);
s32 func_00185050(s32, s32, s32);
void func_00184FB8(Object *, Source *, Target *);

void func_00184E38(Object *arg0, Source *arg1, Target *arg2)
{
    void *player;
    s32 count;
    s32 type;
    s32 w0;
    s32 w1;
    s32 w2;
    s32 w3;
    s32 word;
    s32 extra_0;
    s32 extra_1;
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 e;
    s32 first;
    s32 second;

    player = arg0->player;
    a = arg1->x20;
    type = func_00185080(arg1->x1C);
    w0 = arg1->x0;
    w1 = arg1->x4;
    w2 = arg1->x8;
    w3 = arg1->xC;
    word = func_001850C0(arg1->x10);
    e = arg1->x2C;
    extra_0 = arg1->x24;
    c = arg1->x34;
    b = arg1->x18;
    d = arg1->x30;
    extra_1 = arg1->x28;
    if (func_0019FA28(player, &count) != 0)
        func_0018B740(D_0041D0A0);
    first = func_00185050(c, count, b);
    second = func_00185050(d, count, b);
    arg2->x0 = a;
    arg2->type = type;
    arg2->x8 = w0;
    arg2->xC = w1;
    arg2->x10 = w2;
    arg2->x14 = w3;
    arg2->x18 = word;
    arg2->count = count;
    arg2->first = first;
    arg2->x24 = c;
    arg2->x28 = b;
    arg2->x2C = e;
    arg2->second = second;
    arg2->x34 = d;
    arg2->x38 = extra_0;
    arg2->x3C = extra_1;
    func_00184FB8(arg0, arg1, arg2);
}
