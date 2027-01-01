#include "common.h"

typedef struct Object {
    u8 pad_00[0x4C];
    void *unknown_4C;
    u8 pad_50[0x168];
    s32 unknown_1B8;
} Object;

s32 func_00188190(Object *);
s32 func_0018B740(const char *, ...);
void func_00186D70(Object *, void *);
void func_0016B0C0(void *);
void func_0018A490(Object *, s32);
void func_0018A5E0(Object *, s32);
void func_0018A550(Object *);

extern const char D_0041E498[];
extern const char D_0041E4C8[];

void func_0018A638(Object *arg0, void *arg1)
{
    if (func_00188190(arg0) == 0) {
        func_0018B740(D_0041E498);
        return;
    }
    if (arg1 == NULL) {
        func_0018B740(D_0041E4C8);
        return;
    }
    func_00186D70(arg0, arg1);
    func_0016B0C0(arg0->unknown_4C);
    func_0018A490(arg0, arg0->unknown_1B8);
    func_0018A5E0(arg0, 1);
    func_0018A550(arg0);
}
