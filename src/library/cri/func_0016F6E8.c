#include "common.h"

typedef struct Object {
    u8 pad_00[0xC];
    s32 unknown_0C;
    s32 unknown_10;
    s32 unknown_14;
    s32 unknown_18;
    s32 pad_1C;
    s32 unknown_20;
    s32 pad_24;
    s32 unknown_28;
    s32 unknown_2C;
    s32 unknown_30;
    s32 unknown_34;
} Object;

void func_0016EF58(void);
void func_0016EF70(void);

void func_0016F6E8(Object *arg0)
{
    func_0016EF58();
    arg0->unknown_0C = 0;
    arg0->unknown_10 = arg0->unknown_20;
    arg0->unknown_14 = 0;
    arg0->unknown_18 = 0;
    arg0->unknown_28 = 0;
    arg0->unknown_2C = 0;
    arg0->unknown_30 = 0;
    arg0->unknown_34 = 0;
    func_0016EF70();
}
