#include "common.h"

typedef struct Pair {
    s32 x0;
    s32 x4;
} Pair;

typedef struct Out {
    s32 x0;
    s32 x4;
    s32 x8;
    s32 xC;
    s32 x10;
    s32 x14;
} Out;

typedef struct Object {
    struct Vt *vt;
    u8 p[420];
    s32 x1A8;
    s32 x1AC;
    s32 x1B0;
} Object;

struct Vt {
    u8 p[32];
    s32 (*f)(Object *);
};

typedef struct Sub {
    s32 x0;
    s32 x4;
    s32 x8;
} Sub;

s64 func_00187660(Object *);
void func_00187758(Pair *, s32, Pair *);
void func_00187870(Pair *, s32, Pair *);
void func_00187970(Pair *, s32, s32, s32, Pair *);
void func_001876D0(Pair *, const char *, const char *, s32 *);
void func_00187670(Pair *, const char *, const char *, Pair *);

extern const char D_0041D738[];
extern const char D_0041D740[];
extern const char D_0041D748[];
extern const char D_0041D750[];
extern const char D_0041D758[];

s32 func_00187470(Object *arg0, s32 arg1, s32 *arg2, s32 arg3, s32 arg4, Out *arg5)
{
    s32 id;
    Sub *sub = (Sub *)&arg0->x1A8;
    Pair a;
    Pair b;
    Pair c;
    Pair d;
    Pair e;

    arg5->x4 = 0;
    arg5->x8 = 0;
    arg5->xC = 0;
    arg5->x10 = 0;
    arg5->x14 = 0;
    if (arg0->vt->f(arg0) != 2)
        return 0;
    if (func_00187660(arg0) != 1)
        return 0;
    a.x0 = sub->x4;
    a.x4 = sub->x8;
    func_00187758(&a, arg1, &b);
    if (b.x0 == 0)
        return 0;
    func_00187870(&b, arg2[0], &c);
    if (b.x0 == 0)
        return 0;
    func_00187970(&c, arg3, arg4, arg2[1], &d);
    if (d.x0 == 0)
        return 0;
    func_001876D0(&c, D_0041D738, D_0041D740, &arg5->xC);
    func_001876D0(&d, D_0041D748, D_0041D740, &arg5->x10);
    func_001876D0(&d, D_0041D750, D_0041D740, &arg5->x14);
    func_00187670(&d, D_0041D758, D_0041D740, &e);
    arg5->x4 = e.x0;
    arg5->x8 = e.x4;
    if (arg2[2] != 0) {
        id = d.x0;
        if (arg2[2] == id)
            goto same;
        arg2[2] = id;
        arg5->x0 = 1;
    } else {
        id = d.x0;
        arg2[2] = id;
        arg5->x0 = 1;
    }
    goto end;
same:
    arg5->x0 = 0;
end:;
    return 1;
}
