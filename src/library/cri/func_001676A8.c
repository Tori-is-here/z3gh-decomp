#include "common.h"

typedef struct Object {
    u8 pad_00[0x2];
    s8 unknown_02;
    u8 pad_03[0x9];
    s32 unknown_0C;
    s32 unknown_10;
    s32 unknown_14;
    u8 pad_18[0x4];
    void *unknown_1C;
} Object;

void func_001713F0(void);
void func_00171468(void);
s32 func_001655A8(void *);
void func_00165368(void *);

void func_001676A8(Object *arg0)
{
    if (arg0->unknown_1C == NULL)
        return;
    func_001713F0();
    switch (func_001655A8(arg0->unknown_1C)) {
    case 9:
        arg0->unknown_02 = 3;
        func_00165368(arg0->unknown_1C);
        arg0->unknown_1C = NULL;
        break;
    case 3:
        arg0->unknown_14 = arg0->unknown_10;
        arg0->unknown_0C += arg0->unknown_10;
        arg0->unknown_02 = 1;
        func_00165368(arg0->unknown_1C);
        arg0->unknown_1C = NULL;
        break;
    case 0:
        arg0->unknown_02 = 0;
        func_00165368(arg0->unknown_1C);
        arg0->unknown_1C = NULL;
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
