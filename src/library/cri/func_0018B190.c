#include "common.h"

typedef struct Timer {
    s32 unknown_00;
    s32 unknown_04;
    s32 unknown_08;
    s32 unknown_0C;
    s32 unknown_10;
    s32 unknown_14;
} Timer;

typedef struct Object {
    u8 pad_00[0x40];
    s32 unknown_40;
    u8 pad_44[0x250];
    Timer timer;
} Object;

s32 func_0018B410(void);
void func_0018AD10(void);
s32 func_0018ADD8(s32 *, s32 *, s32 *);
s32 func_0016F5A0(s32, s32, s32);
s32 func_0018AE40(s32, s32);
void func_0018B740(const char *);
void func_00192138(s32, s32, s32, s32, s32);

extern const char D_0041E6C0[];
extern const char D_0041E6F0[];
extern const char D_0041E718[];

s32 func_0018B190(Object *arg0, s32 arg1, s32 arg2, s32 arg3)
{
    Timer *timer = &arg0->timer;
    s32 first;
    s32 second;
    s32 third;
    s32 handle;
    s32 pool;
    s32 result;

    if (func_0018B410() == 0)
        return 0;
    func_0018AD10();
    handle = arg0->unknown_40;
    timer->unknown_04 = arg1;
    timer->unknown_08 = arg2;
    timer->unknown_10 = arg3;
    if (arg2 < func_0018ADD8(&first, &second, &third)) {
        func_0018B740(D_0041E6C0);
        return 0;
    }
    arg2 = func_0016F5A0(arg1 + first, second, third);
    if (arg2 == 0) {
        func_0018B740(D_0041E6F0);
        return 0;
    }
    timer->unknown_0C = arg2;
    result = func_0018AE40(arg1, first);
    if (result == 0) {
        func_0018B740(D_0041E718);
        return 0;
    }
    timer->unknown_14 = result;
    timer->unknown_00 = 1;
    func_00192138(handle, arg3 + 0xC0, arg2, 0, 0);
    return result;
}
