#include "common.h"

typedef struct Object {
    u8 pad_00[0x1];
    s8 unknown_01;
    u8 pad_02[0x22];
    s32 unknown_24;
} Object;

void func_0015E250(void *);
void func_001574C8(void);

void func_0015E2B8(Object *arg0)
{
    func_0015E250(arg0);
    do {
    loop_1:
        func_001574C8();
        if (arg0->unknown_01 != 1) {
            goto loop_1;
        }
    } while (arg0->unknown_24 != 0);
}
