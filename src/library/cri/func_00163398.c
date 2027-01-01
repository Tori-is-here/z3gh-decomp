#include "common.h"

extern void *volatile D_003C7D88;

typedef struct Object {
    s32 unknown_00;
    void (*unknown_04)(void (*)(void), s32);
} Object;

void func_001631A0(const char *);
void func_00163170(void);
Object *func_00163428(s32, s32);

extern const char D_004197D0[];
extern const char D_004197F8[];
extern const char D_00419820[];

void func_00163398(s32 arg0, s32 arg1)
{
    Object *object;
    D_003C7D88;

    if (arg0 == 0) {
        func_001631A0(D_004197D0);
        return;
    }
    if (arg1 == 0) {
        func_001631A0(D_004197F8);
        return;
    }
    object = func_00163428(arg0, arg1);
    if (object == NULL) {
        func_001631A0(D_00419820);
        return;
    }
    if (object->unknown_04 != NULL)
        object->unknown_04(func_00163170, 0);
}
