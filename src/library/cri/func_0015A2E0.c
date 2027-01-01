#include "common.h"

typedef struct Object {
    u8 pad_00[0x1];
    s8 unknown_01;
} Object;

void func_00159FF8(void *);

void func_0015A2E0(Object *arg0)
{
    func_00159FF8(arg0);
    arg0->unknown_01 = 1;
}
