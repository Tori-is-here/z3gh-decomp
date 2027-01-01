#include "common.h"

typedef struct Object {
    s8 unknown_00;
    s8 unknown_01;
    s8 unknown_02;
    u8 pad_03[0x29];
    s32 unknown_2C;
    u8 pad_30[0xC];
    s32 unknown_3C;
} Object;

extern Object D_003C7E18[];

s32 sceSifDmaStat(s32);
void func_00166600(Object *);
void func_00167540(void);

void func_00166978(void)
{
    s32 i;

    for (i = 0; i < 32; i++) {
        if (D_003C7E18[i].unknown_01 == 1 && D_003C7E18[i].unknown_02 == 1 &&
            sceSifDmaStat(D_003C7E18[i].unknown_2C) >= 0)
            return;
    }
    for (i = 0; i < 32; i++) {
        if (D_003C7E18[i].unknown_00 == 1)
            func_00166600(&D_003C7E18[i]);
    }
    func_00167540();
}
