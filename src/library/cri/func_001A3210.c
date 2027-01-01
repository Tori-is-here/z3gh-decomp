#include "common.h"

typedef struct Object {
    s32 unknown_00;
    s32 kind;
} Object;

void func_001A3320(Object *, s32, s32);
void func_001A4390(Object *, s32, const void *);

extern const u8 D_0041F160[];

void func_001A3210(Object *arg0, s32 arg1, s32 arg2)
{
    switch (arg0->kind) {
    case 0x11:
        break;
    case 0x21:
        func_001A3320(arg0, arg1, arg2);
        break;
    case 0x31:
    case 0x41:
    case 0x51:
    case 0x61:
    case 0x71:
    default:
        func_001A4390(arg0, arg1, D_0041F160);
        break;
    }
}
