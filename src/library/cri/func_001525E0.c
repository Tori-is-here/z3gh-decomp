#include "common.h"

typedef struct Object {
    s32 unknown_00;
    s32 unknown_04;
    void *unknown_08;
    u8 pad_0C[0xDC];
    s32 unknown_E8;
} Object;

extern void (*D_003B7898)(void);

void func_00162FC0(void *);

void func_001525E0(Object *arg0)
{
    if (arg0->unknown_E8 != 0)
        D_003B7898();
    func_00162FC0(arg0->unknown_08);
    arg0->unknown_04 = 0;
}
