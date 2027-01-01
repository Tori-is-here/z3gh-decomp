#include "common.h"

typedef struct Object {
    u8 pad_00[0xB44];
    void *unknown_B44;
    s32 unknown_B48;
} Object;

typedef struct Param {
    u8 pad_00[0x8];
    s32 unknown_08;
    s32 unknown_0C;
    u8 pad_10[0x10];
    s32 unknown_20;
} Param;

void func_001A0710(Object *, s32, s32);
void func_001A0670(Object *, s32, s32);
void func_001A04F0(Object *, Param *);
void func_0019DF20(Object *, s32, s32);
void func_001A0690(Object *, s32, s32);
void func_001A0590(Object *, Param *);
void func_001A06B0(Object *, s32, s32);
void func_001A0630(Object *, Param *);

void func_001A0400(Object *arg0, Param *arg1)
{
    func_001A0710(arg0, 0, 1);
    if (arg1->unknown_08 != 0) {
        func_001A0670(arg0, 1, 1);
        func_001A04F0(arg0, arg1);
    } else {
        func_0019DF20(arg0, 5, 0);
        arg0->unknown_B44 = 0;
    }
    if (arg1->unknown_0C != 0) {
        func_001A0690(arg0, 1, 2);
        func_001A0590(arg0, arg1);
    } else {
        func_0019DF20(arg0, 6, 0);
        arg0->unknown_B48 = 0;
    }
    if (arg1->unknown_20 != 0) {
        func_001A06B0(arg0, 1, 7);
        func_001A0630(arg0, arg1);
    }
}
