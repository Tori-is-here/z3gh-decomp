#include "common.h"

typedef struct Object {
    s32 unknown_00;
    void *unknown_04;
} Object;

extern const char D_0041F478[];
extern const char D_0041F480[];

void *func_001A3FE0(u32 *, const char *);
void func_001A3368(Object *, u32 *, s32);
void func_001A3298(Object *, u32 *, s32);
void func_001A4390(Object *, u32 *, const char *);

void func_001A3F00(Object *arg0, u32 *arg1, s32 arg2)
{
    u32 kind = *arg1;

    if (arg0->unknown_04 == 0)
        arg0->unknown_04 = func_001A3FE0(arg1, D_0041F478);
    switch (kind) {
    case 1:
        func_001A3368(arg0, arg1, arg2);
        break;
    case 2:
        func_001A3298(arg0, arg1, arg2);
        break;
    case 3:
    default:
        func_001A4390(arg0, arg1, D_0041F480);
        break;
    }
}
