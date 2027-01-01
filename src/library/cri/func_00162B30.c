#include "common.h"

typedef struct Object {
    u8 pad_00[0x2];
    s8 unknown_02;
    u8 pad_03[0x1];
    void *unknown_04;
    void *unknown_08;
} Object;

s32 ADXT_GetStat(Object *);
s32 func_0015E150(void *);
void func_0015A2B0(void *);

void func_00162B30(Object *arg0)
{
    if (arg0->unknown_08 == NULL)
        return;
    if (ADXT_GetStat(arg0) == 0)
        return;
    switch (arg0->unknown_02) {
    case 0:
    case 1:
        if (func_0015E150(arg0->unknown_08) == 3)
            func_0015A2B0(arg0->unknown_04);
        break;
    case 2:
        func_0015A2B0(arg0->unknown_04);
        break;
    case 3:
    case 4:
        break;
    }
}
