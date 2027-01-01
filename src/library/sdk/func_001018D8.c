#include "common.h"

typedef struct Object {
    u8 pad_00[0x10];
    volatile u32 unknown_10;
} Object;

void format_deci2_debug_output(const char *, ...);
void func_00102000(Object *);

extern const char D_00414388[];

void func_001018D8(Object *arg0, u32 arg1, s32 arg2)
{
    s32 count = arg2 != 0 ? arg2 : 0x1000000;

    while (arg0->unknown_10 < arg1)
        if (--count < 0) {
            format_deci2_debug_output(D_00414388);
            func_00102000(arg0);
        }
}
