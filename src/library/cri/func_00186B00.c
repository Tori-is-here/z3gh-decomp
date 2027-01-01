#include "common.h"

typedef struct Object {
    u8 pad_00[0xC];
    s32 unknown_0C;
    u8 pad_10[0x30];
    s32 unknown_40;
    u8 pad_44[0x32];
    s8 unknown_76;
    u8 pad_77[0x21D];
    s32 unknown_294;
} Object;

s32 func_00188190(Object *);
void func_0018B740(const char *, ...);
s32 func_00185FF8(void);
s32 func_0019E048(s32, s32, s32 *);
void func_0018C470(Object *);
s32 func_0019AA58(s32, s32);
s32 func_00186170(s32);
void func_0018B068(s32 *, s32);

extern const char D_0041D638[];
extern const char D_0041D660[];
extern const char D_0041D688[];
extern const char D_0041D690[];

void func_00186B00(Object *arg0, s32 arg1)
{
    s32 handle;
    s32 value;

    if (func_00188190(arg0) == 0) {
        func_0018B740(D_0041D638);
        return;
    }
    {
        s32 mode = arg0->unknown_76;
        handle = arg0->unknown_40;
        if (mode == 0 && arg1 == 0)
            return;
    }
    if (func_00185FF8() == 1 && arg0->unknown_0C == 1) {
        if (func_0019E048(handle, 6, &value) == 0) {
            if (value == 1)
                func_0018C470(arg0);
        } else {
            func_0018C470(arg0);
        }
    }
    if (func_0019AA58(handle, arg1) != 0) {
        func_00186170(-310);
        func_0018B740(D_0041D660, arg1 == 1 ? D_0041D688 : D_0041D690);
    }
    func_0018B068(&arg0->unknown_294, arg1);
    arg0->unknown_76 = arg1;
}
