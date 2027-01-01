#include "common.h"

typedef struct Object {
    u8 pad_00[0xA0];
    s32 unknown_A0;
    s32 unknown_A4;
} Object;

void func_00153988(void);
void func_001539A0(void);

s32 func_0015B168(Object *arg0, s32 arg1)
{
    func_00153988();
    if (arg1 > 0) {
        arg0->unknown_A0 = (s32)(arg0->unknown_A0 + arg1);
    } else {
        arg0->unknown_A4 = (s32)(arg0->unknown_A4 - arg1);
    }
    func_001539A0();
    return arg1;
}
