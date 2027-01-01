#include "common.h"

typedef struct Object Object;

s32 func_00188190(Object *);
s32 func_0018B740(const char *, ...);
s32 func_0018A780(Object *);
void *func_0018A9A0(Object *, s32);
void *func_0018A9B8(Object *, void *);

extern const char D_0041E5F8[];
extern const char D_0041E628[];

void *func_0018A8E0(Object *arg0, s32 arg1)
{
    if (func_00188190(arg0) == 0) {
        func_0018B740(D_0041E5F8);
        return NULL;
    }
    if (arg1 >= func_0018A780(arg0))
        return NULL;
    if (arg1 < 0) {
        func_0018B740(D_0041E628, arg1);
        return NULL;
    }
    return func_0018A9B8(arg0, func_0018A9A0(arg0, arg1));
}
