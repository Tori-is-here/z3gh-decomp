#include "common.h"

typedef struct Object {
    u8 pad_00[0x31E8];
    s32 unknown_31E8;
} Object;

void func_0019D380();
void func_0019DBE0(void *);

void func_0019D338(Object *arg0)
{
    if (arg0->unknown_31E8 == 0) {
        return;
    }
    func_0019D380();
    func_0019DBE0(arg0);
}
