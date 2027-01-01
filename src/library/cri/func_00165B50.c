#include "common.h"

typedef struct File {
    s8 unknown_00;
    s8 unknown_01;
    s8 state;
    s8 pad_03;
    s32 stopped;
    u8 pad_08[0x10];
    s32 unknown_18;
    s32 unknown_1C;
    s32 unknown_20;
    s32 unknown_24;
    s64 position;
    s32 handle;
    s32 error;
} File;

extern volatile s32 D_003C7DF0;
extern volatile s32 D_003C7DF4;

void func_00165608(File *);
void func_001661B8(s32);
s64 func_00166398(s32, s64, s32);
s64 func_00166588(s32, s32, s32);
s32 func_00166450(s32, s32, s32 *);

void func_00165B50(File *arg0)
{
    s64 result;

    if (arg0->stopped == 1) {
        switch (arg0->state) {
        case 2:
            func_00165608(arg0);
            arg0->state = 0;
            D_003C7DF4++;
        case 1:
        case 3:
        case 9:
            arg0->state = 0;
            break;
        case 0:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            break;
        }
        arg0->stopped = 0;
    }
    if (arg0->state == 1) {
        func_001661B8(0x2000);
        result = func_00166398(arg0->handle, arg0->position << 11, 0);
        func_001661B8(0x2001);
        if (result < 0) {
            arg0->state = 9;
            arg0->error = result;
        }
        func_001661B8(0x2100);
        result = func_00166588(arg0->handle, arg0->unknown_18, arg0->unknown_20);
        func_001661B8(0x2101);
        if (result >= 0) {
            arg0->state = 2;
            D_003C7DF0++;
        } else {
            arg0->state = 9;
            arg0->error = result;
        }
    }
    if (arg0->state == 2) {
        s32 busy;
        func_001661B8(0x2200);
        if (func_00166450(arg0->handle, 1, &busy) < 0) {
            func_001661B8(0x2201);
            arg0->state = 9;
            arg0->error = -1;
        } else {
            func_001661B8(0x2202);
            if (busy == 0) {
                arg0->state = 3;
                D_003C7DF4++;
            }
        }
    }
}
