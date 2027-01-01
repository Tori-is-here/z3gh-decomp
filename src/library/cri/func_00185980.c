#include "common.h"

typedef struct Object {
    u8 pad_00[0x40];
    s32 unknown_40;
} Object;

void func_0019DDF8(s32, s32, s32 *);
extern s32 func_001859D0;

void func_00185980(Object *arg0)
{
    s32 temp_s1;

    temp_s1 = arg0->unknown_40;
    func_0019DDF8(temp_s1, 0x4B, &func_001859D0);
    func_0019DDF8(temp_s1, 0x4C, arg0);
}
