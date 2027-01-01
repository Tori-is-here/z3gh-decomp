#include "common.h"

typedef struct Object {
    u8 pad_00[0xAC];
    void *unknown_AC;
} Object;
extern const char D_0041DE68[];
extern const char D_0041DE98[];
extern const char D_0041DEC8[];
extern const char D_0041DEF8[];
s32 func_0018B740(const char *, ...);
s32 func_00188190(Object *);
void func_00188E50(Object *, s32 *, s32 *);
void func_001A5568(void *, s32 *, void *);
void func_001A55A8(void *, s32 *, void *);
void *func_00188E28(Object *arg0) { return arg0->unknown_AC; }
void func_00189220(Object *arg0, s32 *arg1, void *arg2)
{
    s32 buffer[36];
    void *handle;
    if (func_00188190(arg0) == 0) {
        func_0018B740(D_0041DE68);
        return;
    }
    if (*arg1 == 0) {
        func_0018B740(D_0041DE98);
        return;
    }
    handle = func_00188E28(arg0);
    func_00188E50(arg0, arg1, buffer);
    func_001A5568(handle, buffer, arg2);
}
void func_001892C8(Object *arg0, s32 *arg1, void *arg2)
{
    s32 buffer[36];
    void *handle;
    if (func_00188190(arg0) == 0) {
        func_0018B740(D_0041DEC8);
        return;
    }
    if (*arg1 == 0) {
        func_0018B740(D_0041DEF8);
        return;
    }
    handle = func_00188E28(arg0);
    func_00188E50(arg0, arg1, buffer);
    func_001A55A8(handle, buffer, arg2);
}
