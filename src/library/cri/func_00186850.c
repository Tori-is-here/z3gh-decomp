#include "common.h"

typedef struct Object {
    u8 pad_00[0x1D0];
    s32 unknown_1D0;
    s32 unknown_1D4;
} Object;

void func_001866C0(void *);
void func_00186A00();
void func_00186DE8(void *, s32);
void func_00187C30(void *, s32, s32);
void func_00187C38(void *, s32, s32);

void func_00186850(Object *arg0, s32 arg1, s32 arg2, s32 arg3)
{
    arg0->unknown_1D0 = (s32)arg0->unknown_1D4;
    func_00186A00();
    func_001866C0(arg0);
    func_00186DE8(arg0, arg1);
    func_00187C30(arg0, arg2, arg3);
    func_00187C38(arg0, arg2, arg3);
}
