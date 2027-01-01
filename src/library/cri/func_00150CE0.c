#include "common.h"

typedef struct Object {
    u8 pad_00[0x9C];
    s16 unknown_9C;
} Object;

void func_001509C8();
void func_00150B60();

void func_00150CE0(Object *arg0)
{
    if (arg0->unknown_9C == 1) {
        func_00150B60();
        return;
    }
    func_001509C8();
}
