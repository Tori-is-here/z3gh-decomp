#include "common.h"

typedef struct Object {
    s8 unknown_00;
    s8 unknown_01;
} Object;

extern Object D_003C7D98;
extern s32 D_003C7DD4;
extern volatile s32 D_003C7DD8;
extern volatile s32 D_003C7DDC;

s32 func_00171E80(s32 *);
void func_00171420(void);
void func_00165980(Object *);
void func_00171498(void);
void func_00165B50(Object *);

void func_00165D30(void)
{
    Object *object = &D_003C7D98;

    if (func_00171E80(&D_003C7DD4) == 0)
        return;
    if (object->unknown_01 == 1) {
        if (D_003C7DD8 == 1)
            func_00171420();
        func_00165980(object);
        if (D_003C7DD8 == 1)
            func_00171498();
    }
    if (object->unknown_01 == 2) {
        if (D_003C7DDC == 1)
            func_00171420();
        func_00165B50(object);
        if (D_003C7DDC == 1)
            func_00171498();
    }
    D_003C7DD4 = 0;
}
