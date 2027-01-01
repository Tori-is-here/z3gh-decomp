#include "common.h"

typedef struct Stream {
    struct Methods *methods;
} Stream;

typedef struct Methods {
    u8 pad_00[0xC];
    void (*unknown_0C)(Stream *);
} Methods;

typedef struct Object {
    u8 pad_00[0x1D0];
    Stream *unknown_1D0;
    u8 pad_1D4[0x20];
    Stream *unknown_1F4;
    void *unknown_1F8;
    s32 unknown_1FC;
} Object;

s32 func_00188190(Object *);
s32 func_0018B740(const char *, ...);
void func_00186A00(Object *);
Stream *func_0016F060(void *, s32);
void func_001866C0(Object *);
void func_00183158(Object *);

extern const char D_0041D590[];

void func_001868D0(Object *arg0, void *arg1, s32 arg2)
{
    Stream *stream;

    if (func_00188190(arg0) == 0) {
        func_0018B740(D_0041D590);
        return;
    }
    func_00186A00(arg0);
    arg0->unknown_1F4->methods->unknown_0C(arg0->unknown_1F4);
    stream = func_0016F060(arg1, arg2);
    arg0->unknown_1F8 = arg1;
    arg0->unknown_1F4 = stream;
    arg0->unknown_1D0 = stream;
    arg0->unknown_1FC = arg2;
    func_001866C0(arg0);
    func_00183158(arg0);
}
