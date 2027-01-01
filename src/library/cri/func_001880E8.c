#include "common.h"

typedef struct Object {
    u8 pad_00[0x44];
    s32 unknown_44;
} Object;

void func_0018AA28(void *, s32);
void func_0018C6B0(s32);

void func_001880E8(Object *arg0, s32 arg1)
{
    func_0018C6B0(arg0->unknown_44);
    func_0018AA28(arg0, arg1);
}
