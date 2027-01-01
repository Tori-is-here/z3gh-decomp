#include "common.h"

typedef struct Object Object;
typedef struct Methods {
    u8 pad_00[0x20];
    s32 (*unknown_20)(Object *);
} Methods;

struct Object {
    Methods *methods;
    u8 pad_004[0x18C];
    s32 unknown_190;
};

void func_0018B740(const char *);
s32 func_00188190(Object *);
s32 func_00185878(Object *);
void func_00189470(Object *, s32);

extern const char D_0041DF28[];
extern const char D_0041DF60[];
extern const char D_0041DFA8[];

void func_00189370(Object *arg0, u32 arg1)
{
    Object *object = arg0;
    s32 value = arg1;

    if (func_00188190(object) == 0) {
        func_0018B740(D_0041DF28);
        return;
    }
    if (object->unknown_190 == 0) {
        if (value == 0x101) {
            func_0018B740(D_0041DF60);
            return;
        }
        if (value == 0) {
            func_0018B740(D_0041DFA8);
            return;
        }
    }
    if (object->methods->unknown_20(object) == 2 && arg1 == 0) {
        value = func_00185878(object);
        if (value == -1)
            value = 17;
    }
    func_00189470(object, value);
}
