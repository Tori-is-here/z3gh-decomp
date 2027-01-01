#include "common.h"

typedef struct Object {
    u8 pad_00[0x88];
    void *unknown_88;
} Object;

s32 func_001539B8(s32, s32, s32, s32);
void func_0015BDF8(void *, s16, s16);
void func_0015BC70(void *, s16, s16);

void func_0015BE08(Object *arg0, s16 arg1, s32 arg2)
{
    s32 stack[4];

    func_001539B8(arg1, arg2, stack, ((u8 *)stack + 0x2));
    func_0015BDF8(arg0, stack[0], (*(s16 *)((u8 *)stack + 0x2)));
    func_0015BC70(arg0->unknown_88, stack[0], (*(s16 *)((u8 *)stack + 0x2)));
}
