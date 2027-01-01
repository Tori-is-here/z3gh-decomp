#include "common.h"

typedef struct Object {
    u8 pad_00[0x1];
    s8 unknown_01;
    s8 unknown_02;
} Object;

extern s32 D_003C7DD4;
extern Object D_003C7D98;
extern volatile s32 D_003C7DF4;

void func_001713C0(void);
void func_001713D8(void);
void func_001655B0(void);
void func_001655E0(Object *);
void func_00165608(Object *);

void func_001656D8(Object *arg0)
{
    s16 i;

    for (i = 0; i < 1000; i++) {
        func_001713C0();
        if (*(volatile s32 *)&D_003C7DD4 == 1) {
            func_001713D8();
            func_001655B0();
            continue;
        }
        D_003C7DD4 = 1;
        func_001713D8();
        break;
    }
    if (arg0->unknown_02 == 2) {
        Object *object = &D_003C7D98;
        if (object->unknown_01 == 1)
            func_001655E0(arg0);
        if (object->unknown_01 == 2)
            func_00165608(arg0);
        if (arg0->unknown_02 != 9) {
            arg0->unknown_02 = 3;
            D_003C7DF4++;
        }
    }
    D_003C7DD4 = 0;
}
