#include "common.h"

typedef struct Object {
    u8 pad_00[0x1B8];
    char *name;
    s32 size;
} Object;

s32 func_0018B740(const char *, ...);
s32 strlen_001284F0(const char *);
char *strncpy_00128990(char *, const char *, u32);
char *strcpy_001283D8(char *, const char *);

extern const char D_0041D6D0[];

char *func_00186D70(Object *arg0, const char *arg1)
{
    if (arg0->size < (s32)strlen_001284F0(arg1)) {
        func_0018B740(D_0041D6D0);
        return strncpy_00128990(arg0->name, arg1, arg0->size);
    } else
        return strcpy_001283D8(arg0->name, arg1);
}
