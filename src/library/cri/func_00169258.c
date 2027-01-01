#include "common.h"

typedef struct Object {
    u8 pad_00[0x2];
    s8 unknown_02;
    u8 pad_03[0x19];
    s32 unknown_1C;
    u8 pad_20[0x4];
    s32 unknown_24;
    s32 unknown_28;
    void *unknown_2C;
} Object;

void func_001713F0(void);
void func_00171468(void);
s32 func_001655A8(void *);
void func_00165368(void *);

void func_00169258(Object *arg0)
{
    if (arg0->unknown_2C == NULL)
        return;
    func_001713F0();
    switch (func_001655A8(arg0->unknown_2C)) {
    case 9:
        arg0->unknown_02 = 3;
        func_00165368(arg0->unknown_2C);
        arg0->unknown_2C = NULL;
        break;
    case 3:
        arg0->unknown_28 = arg0->unknown_24;
        arg0->unknown_1C += arg0->unknown_24;
        arg0->unknown_02 = 1;
        func_00165368(arg0->unknown_2C);
        arg0->unknown_2C = NULL;
        break;
    case 0:
        arg0->unknown_02 = 0;
        func_00165368(arg0->unknown_2C);
        arg0->unknown_2C = NULL;
        break;
    case 1:
    case 2:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        break;
    }
    func_00171468();
}
