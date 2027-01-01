#include "common.h"

typedef struct Object {
    u8 pad_00[0x200];
    s32 unknown_200;
} Object;

void func_00184A98();
void func_00184AA0(s32);
void func_00184B48(void *);

void func_00184A48(Object *arg0, s32 arg1)
{
    if (arg0->unknown_200 != 0) {
        func_00184A98(arg0, arg1);
    } else {
        func_00184AA0(arg1);
    }
    func_00184B48(arg0);
}
